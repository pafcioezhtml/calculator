import Foundation
import CalcEngine

struct HistoryEntry: Identifiable {
    let id = UUID()
    let expression: String
    let result: String
}

@MainActor
class CalculatorViewModel: ObservableObject {
    @Published var expression: String = ""
    @Published var result: String?
    @Published var error: String?
    @Published var history: [HistoryEntry] = []

    func calculate() {
        let input = expression.trimmingCharacters(in: .whitespaces)
        guard !input.isEmpty else { return }

        result = nil
        error = nil

        var errorPtr: UnsafeMutablePointer<CChar>?
        let resultPtr = calc_eval(input, &errorPtr)

        if let resultPtr = resultPtr {
            let value = String(cString: resultPtr)
            free(resultPtr)
            result = value
            history.insert(HistoryEntry(expression: input, result: value), at: 0)
        } else if let errorPtr = errorPtr {
            let message = String(cString: errorPtr)
            free(errorPtr)
            error = message
        } else {
            error = "Unknown error"
        }
    }
}
