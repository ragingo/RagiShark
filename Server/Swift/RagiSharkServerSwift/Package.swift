// swift-tools-version: 6.4

import PackageDescription

let package = Package(
    name: "RagiSharkServerSwift",
    platforms: [
        .macOS(.v27),
    ],
    targets: [
        .executableTarget(
            name: "RagiSharkServerSwift",
            path: "RagiSharkServerSwift/Sources"
        ),
    ],
    swiftLanguageModes: [.v5]
)
