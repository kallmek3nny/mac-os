import Metal

let devices = MTLCopyAllDevices()
print("metal_device_count=\(devices.count)")
for (index, device) in devices.enumerated() {
    print("device[\(index)].name=\(device.name)")
    print("device[\(index)].low_power=\(device.isLowPower)")
    print("device[\(index)].removable=\(device.isRemovable)")
    print("device[\(index)].headless=\(device.isHeadless)")
}
