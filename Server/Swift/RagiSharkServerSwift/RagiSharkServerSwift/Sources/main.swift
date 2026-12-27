//
//  main.swift
//  RagiSharkServerSwift
//
//  Created by ragingo on 2021/12/12.
//

import Foundation

func main() {
    var arguments: [String: String] = [:]
    var commandLineArguments = CommandLine.arguments.dropFirst().makeIterator()
    while let key = commandLineArguments.next() {
        guard let value = commandLineArguments.next() else {
            print("Missing value for \(key)")
            exit(EXIT_FAILURE)
        }
        arguments[key] = value
    }

    let app = App()
    app.run(arguments: arguments)
}

main()
