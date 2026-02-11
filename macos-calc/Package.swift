// swift-tools-version: 5.9

import PackageDescription

let package = Package(
    name: "CalcApp",
    platforms: [.macOS(.v13)],
    targets: [
        .target(
            name: "CalcEngine",
            publicHeadersPath: "include"
        ),
        .executableTarget(
            name: "CalcApp",
            dependencies: ["CalcEngine"]
        ),
    ],
    cxxLanguageStandard: .cxx17
)
