// SPDX-License-Identifier: MIT
// Compare SwiftUI output with an independent software process. The reference
// and the candidate each render their own cards. No display capture is needed.
import AppKit
import Metal
import ObjectiveC
import SwiftUI

private let width = 384, height = 216
private let variants: [(CGFloat, RoundedCornerStyle, Bool)] = [
    (30, .continuous, false), (12, .continuous, false), (50, .continuous, false),
    (30, .circular, false), (30, .continuous, true)
]

private struct Card: View {
    var variant: Int
    var phase: Double
    var body: some View {
        let (radius, style, solid) = variants[variant]
        ZStack {
            Color.black
            let shape = RoundedRectangle(cornerRadius: radius, style: style)
            if solid {
                shape.fill(Color.white).padding(14)
            } else {
                shape.fill(LinearGradient(colors: [.blue, .green], startPoint: .leading, endPoint: .trailing)).padding(14)
            }
            Circle().fill(.red).frame(width: 84, height: 84).offset(x: 90 * cos(phase))
            Text("Tiger Lake").font(.largeTitle).foregroundStyle(Color.white)
        }.frame(width: CGFloat(width), height: CGFloat(height)).drawingGroup()
    }
}

private func fail(_ message: String) -> Never {
    FileHandle.standardError.write(Data((message + "\n").utf8))
    exit(1)
}

@MainActor private func render(_ variant: Int) -> [UInt8] {
    let renderer = ImageRenderer(content: Card(variant: variant, phase: 0.5))
    guard let image = renderer.cgImage, image.width == width, image.height == height else {
        fail("Missing SwiftUI output or unexpected dimensions")
    }
    var bytes = [UInt8](repeating: 0, count: width * height * 4)
    bytes.withUnsafeMutableBytes { raw in
        guard let context = CGContext(data: raw.baseAddress, width: width, height: height, bitsPerComponent: 8,
                                      bytesPerRow: width * 4, space: CGColorSpace(name: CGColorSpace.sRGB)!,
                                      bitmapInfo: CGImageAlphaInfo.premultipliedLast.rawValue) else { fail("No bitmap context") }
        context.draw(image, in: CGRect(x: 0, y: 0, width: width, height: height))
    }
    return bytes
}

@MainActor private func compare(_ actual: [UInt8], _ expected: [UInt8], variant: Int) {
    var peak = 0, sum = 0, close = 0, white = 0, matchedText = 0
    for i in stride(from: 0, to: expected.count, by: 4) {
        var error = 0
        for c in 0..<4 {
            let delta = abs(Int(actual[i+c]) - Int(expected[i+c]))
            error = max(error, delta)
            sum += delta
        }
        peak = max(peak, error)
        if error <= 3 { close += 1 }
        if expected[i+3] != 255 || actual[i+3] != 255 { fail("Unexpected transparency in opaque card") }
        if variant != 4 && min(expected[i], expected[i+1], expected[i+2]) > 220 {
            white += 1
            if min(actual[i], actual[i+1], actual[i+2]) > 210 { matchedText += 1 }
        }
    }
    let mean = Double(sum) / Double(expected.count)
    print("SwiftUI variant \(variant) pixels within 3 = \(close)/\(width*height), max \(peak), mean \(mean), text \(matchedText)/\(white)")
    let red = 4 * (108 * width + 270)
    guard expected[red] > 230, expected[red+1] < 100, expected[0] == 0,
          variant == 4 || (white > 200 && matchedText * 100 >= 98 * white),
          peak <= 48, mean < 0.5, close * 100 >= 99 * width * height else { fail("SwiftUI comparison failed") }
}

@MainActor private func checkWindow() {
    let window = NSWindow(contentRect: NSRect(x: 180, y: 160, width: width, height: height),
                          styleMask: .borderless, backing: .buffered, defer: false)
    let view = NSHostingView(rootView: Card(variant: 0, phase: 0))
    window.contentView = view
    window.orderFrontRegardless()
    defer { window.orderOut(nil) }
    for right in [true, false, true] {
        view.rootView = Card(variant: 0, phase: right ? 0 : .pi)
        RunLoop.current.run(until: Date(timeIntervalSinceNow: 0.35))
        var pixels = [UInt8](repeating: 0, count: width * height * 4)
        guard IGGTCaptureOwnWindow(CGWindowID(window.windowNumber), width, height, &pixels) else {
            fail("Could not capture this test window. Check that the display is awake.")
        }
        var red = 0, xSum = 0, white = 0, green = 0, blue = 0, black = 0
        for i in stride(from: 0, to: pixels.count, by: 4) where pixels[i+3] > 240 {
            let x = (i / 4) % width
            let (r, g, b) = (pixels[i], pixels[i+1], pixels[i+2])
            if r > 220 && g < 100 && b < 100 { red += 1; xSum += x }
            if min(r, g, b) > 210 { white += 1 }
            if x > 295 && g > 155 && b < 160 { green += 1 }
            if x < 90 && b > 190 && g < 180 { blue += 1 }
            if max(r, g, b) < 5 { black += 1 }
        }
        let center = red == 0 ? 0 : xSum / red
        print("SwiftUI window red=\(red) centerX=\(center) white=\(white) green=\(green) blue=\(blue) black=\(black)")
        guard (4400...5900).contains(red), abs(center - (right ? 282 : 102)) < 7,
              white > 300, green > 4500, blue > 4500, black > 12000 else { fail("Window content mismatch") }
    }
}

let args = CommandLine.arguments
let reference = args.count == 2 && args[1] == "--software"
let windowTest = args.count == 2 && args[1] == "--window"
let explicit = args.count == 2 && !windowTest
guard args.count <= 2 else { fail("Usage: probe-swiftui [plugin executable | --window]") }
let executable = URL(fileURLWithPath: args[0]).standardizedFileURL
let path = reference ? executable.deletingLastPathComponent().appendingPathComponent("no-metal.bundle").path : args.last!
if explicit && dlopen(path, RTLD_NOW | RTLD_LOCAL) == nil { fail(String(cString: dlerror())) }
if reference {
    guard MTLCreateSystemDefaultDevice() == nil else { fail("Reference process found a Metal device") }
} else {
    guard let device = MTLCreateSystemDefaultDevice(), device.name.contains("IntelGt"),
          let queue = device.makeCommandQueue() else { fail("Missing IntelGt Metal queue") }
    let expected = explicit ? path : "/Library/GPUBundles/IntelGtMetalDevice.bundle/Contents/MacOS/IntelGtMetalDevice"
    for object in [device as AnyObject, queue as AnyObject] {
        guard let cls = object_getClass(object), let image = class_getImageName(cls),
              String(cString: image) == expected else { fail("Unexpected Metal device or queue implementation") }
    }
}
let app = NSApplication.shared
app.setActivationPolicy(.accessory)
app.finishLaunching()
if windowTest {
    checkWindow()
    exit(0)
}
if reference {
    for variant in variants.indices { FileHandle.standardOutput.write(Data(render(variant))) }
    exit(0)
}
let child = Process(), pipe = Pipe()
child.executableURL = executable
child.arguments = ["--software"]
child.standardOutput = pipe
try child.run()
let bytes = pipe.fileHandleForReading.readDataToEndOfFile()
child.waitUntilExit()
let size = width * height * 4
guard child.terminationStatus == 0 && bytes.count == size * variants.count else { fail("Software control failed") }
for variant in variants.indices {
    compare(render(variant), Array(bytes[(variant*size)..<((variant+1)*size)]), variant: variant)
}
