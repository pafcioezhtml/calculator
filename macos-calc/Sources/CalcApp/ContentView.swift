import SwiftUI
import AppKit

struct ContentView: View {
    @StateObject private var viewModel = CalculatorViewModel()
    @State private var copiedId: String?

    private func copyButton(_ text: String, id: String? = nil) -> some View {
        let buttonId = id ?? text
        return Button(action: {
            NSPasteboard.general.clearContents()
            NSPasteboard.general.setString(text, forType: .string)
            copiedId = buttonId
            DispatchQueue.main.asyncAfter(deadline: .now() + 1.5) {
                if copiedId == buttonId { copiedId = nil }
            }
        }) {
            Image(systemName: copiedId == buttonId ? "checkmark" : "doc.on.doc")
                .font(.caption)
        }
        .buttonStyle(.plain)
        .help("Copy to clipboard")
    }

    var body: some View {
        VStack(spacing: 16) {
            Text("Calculator")
                .font(.title.bold())

            HStack(spacing: 8) {
                TextField("Enter expression (e.g. 2 + 3 * 4)", text: $viewModel.expression)
                    .textFieldStyle(.roundedBorder)
                    .font(.body.monospaced())
                    .onSubmit { viewModel.calculate() }

                Button(action: { viewModel.calculate() }) {
                    Image(systemName: "play.fill")
                        .font(.title3)
                }
                .buttonStyle(.borderedProminent)
                .keyboardShortcut(.return, modifiers: [])
            }

            if let result = viewModel.result {
                HStack {
                    Image(systemName: "checkmark.circle.fill")
                    Text("Result: \(result)")
                        .font(.body.monospaced())
                        .textSelection(.enabled)
                    Spacer()
                    copyButton(result)
                }
                .padding(12)
                .background(Color.green.opacity(0.15))
                .foregroundColor(.green)
                .cornerRadius(8)
            }

            if let error = viewModel.error {
                HStack {
                    Image(systemName: "exclamationmark.triangle.fill")
                    Text("Error: \(error)")
                        .font(.body.monospaced())
                    Spacer()
                }
                .padding(12)
                .background(Color.red.opacity(0.15))
                .foregroundColor(.red)
                .cornerRadius(8)
            }

            if !viewModel.history.isEmpty {
                VStack(alignment: .leading, spacing: 4) {
                    Text("History")
                        .font(.headline)

                    ScrollView {
                        LazyVStack(alignment: .leading, spacing: 6) {
                            ForEach(viewModel.history) { entry in
                                HStack {
                                    Text(entry.expression)
                                        .font(.body.monospaced())
                                        .foregroundColor(.secondary)
                                    Text("=")
                                        .foregroundColor(.secondary)
                                    Text(entry.result)
                                        .font(.body.monospaced().bold())
                                    Spacer()
                                    copyButton(entry.result)
                                }
                                .padding(.vertical, 4)
                                .padding(.horizontal, 8)
                                Divider()
                            }
                        }
                    }
                    .frame(maxHeight: 250)
                }
            }

            Spacer()
        }
        .padding(20)
        .frame(minWidth: 400, minHeight: 300)
    }
}
