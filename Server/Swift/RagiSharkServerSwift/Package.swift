// swift-tools-version: 5.9

import PackageDescription

let package = Package(
    name: "RagiSharkServerSwift",
    platforms: [
        .macOS(.v11),
    ],
    targets: [
        .executableTarget(
            name: "RagiSharkServerSwift",
            path: "RagiSharkServerSwift/Sources"
        ),
    ]
)
