import Darwin
import Dispatch
import Metal

enum ProbeFailure: Error {
    case setup(String)
    case timeout
    case command(String)
    case mismatch(index: Int, expected: UInt32, actual: UInt32)
}

func checkCompute(on device: MTLDevice) throws {
    let source = """
    #include <metal_stdlib>
    using namespace metal;
    kernel void square(device const uint *input [[buffer(0)]],
                       device uint *output [[buffer(1)]],
                       uint index [[thread_position_in_grid]]) {
        if (index < 64) output[index] = input[index] * input[index] + 17;
    }
    """
    let library = try device.makeLibrary(source: source, options: nil)
    guard let function = library.makeFunction(name: "square") else {
        throw ProbeFailure.setup("shader function")
    }
    let pipeline = try device.makeComputePipelineState(function: function)
    let input = (0..<64).map { UInt32($0 * 17 + 3) }
    let length = input.count * MemoryLayout<UInt32>.stride
    let inputBuffer = input.withUnsafeBufferPointer { values in
        device.makeBuffer(bytes: values.baseAddress!, length: length, options: .storageModeShared)
    }
    guard let inputBuffer,
          let outputBuffer = device.makeBuffer(length: length, options: .storageModeShared),
          let queue = device.makeCommandQueue(),
          let command = queue.makeCommandBuffer(),
          let encoder = command.makeComputeCommandEncoder() else {
        throw ProbeFailure.setup("buffers or command encoder")
    }
    memset(outputBuffer.contents(), 0xff, length)
    encoder.setComputePipelineState(pipeline)
    encoder.setBuffer(inputBuffer, offset: 0, index: 0)
    encoder.setBuffer(outputBuffer, offset: 0, index: 1)
    encoder.dispatchThreadgroups(MTLSize(width: 8, height: 1, depth: 1),
                                 threadsPerThreadgroup: MTLSize(width: 8, height: 1, depth: 1))
    encoder.endEncoding()
    let finished = DispatchSemaphore(value: 0)
    command.addCompletedHandler { _ in finished.signal() }
    command.commit()
    guard finished.wait(timeout: .now() + 10) == .success else {
        throw ProbeFailure.timeout
    }
    guard command.status == .completed else {
        throw ProbeFailure.command(String(describing: command.error))
    }
    let output = outputBuffer.contents().bindMemory(to: UInt32.self, capacity: input.count)
    for (index, value) in input.enumerated() {
        let expected = value * value + 17
        guard output[index] == expected else {
            throw ProbeFailure.mismatch(index: index, expected: expected, actual: output[index])
        }
    }
    print("PASS registryID=0x\(String(device.registryID, radix: 16)) shaderResults=64/64")
}

let devices = MTLCopyAllDevices()
print("defaultMetalDevice=\(MTLCreateSystemDefaultDevice()?.name ?? "none")")
print("metalDeviceCount=\(devices.count)")
for device in devices {
    print("device=\(device.name) registryID=0x\(String(device.registryID, radix: 16))")
}
let arguments = Array(CommandLine.arguments.dropFirst())
guard arguments.count <= 1, arguments.isEmpty || UInt64(arguments[0], radix: 16) != nil else {
    print("Usage: metal-compute-smoke [registry-id-in-hex]")
    exit(64)
}
let selected = arguments.first.flatMap { UInt64($0, radix: 16) }
let candidates = devices.filter { selected == nil || $0.registryID == selected }
guard let device = candidates.first, candidates.count == 1 else {
    print(candidates.isEmpty ? "SKIP no matching Metal device" : "Select a registry ID to test")
    exit(candidates.isEmpty ? 2 : 64)
}
do {
    try checkCompute(on: device)
} catch {
    print("FAIL compute: \(error)")
    exit(1)
}
