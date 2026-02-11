import SwiftUI
import UIKit

struct ContentView: View {
    @StateObject private var viewModel = CalculatorViewModel()
    @State private var copiedId: String?

    private func copyButton(_ text: String, id: String? = nil) -> some View {
        let buttonId = id ?? text
        return Button(action: {
            UIPasteboard.general.string = text
            copiedId = buttonId
            DispatchQueue.main.asyncAfter(deadline: .now() + 1.5) {
                if copiedId == buttonId { copiedId = nil }
            }
        }) {
            Image(systemName: copiedId == buttonId ? "checkmark" : "doc.on.doc")
                .font(.caption)
        }
        .buttonStyle(.plain)
    }

    var body: some View {
        NavigationStack {
            ScrollView {
                VStack(spacing: 16) {
                    HStack(spacing: 8) {
                        TextField("e.g. 2 + 3 * 4", text: $viewModel.expression)
                            .textFieldStyle(.roundedBorder)
                            .font(.body.monospaced())
                            .keyboardType(.numbersAndPunctuation)
                            .autocorrectionDisabled()
                            .textInputAutocapitalization(.never)
                            .onSubmit { viewModel.calculate() }

                        Button(action: { viewModel.calculate() }) {
                            Image(systemName: "play.fill")
                                .font(.title3)
                        }
                        .buttonStyle(.borderedProminent)
                    }

                    if let result = viewModel.result {
                        HStack {
                            Image(systemName: "checkmark.circle.fill")
                            Text(result)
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
                            Text(error)
                                .font(.body.monospaced())
                            Spacer()
                        }
                        .padding(12)
                        .background(Color.red.opacity(0.15))
                        .foregroundColor(.red)
                        .cornerRadius(8)
                    }

                    if !viewModel.history.isEmpty {
                        VStack(alignment: .leading, spacing: 8) {
                            Text("History")
                                .font(.headline)

                            ForEach(viewModel.history) { entry in
                                HStack {
                                    VStack(alignment: .leading, spacing: 2) {
                                        Text(entry.expression)
                                            .font(.caption.monospaced())
                                            .foregroundColor(.secondary)
                                        Text(entry.result)
                                            .font(.body.monospaced().bold())
                                    }
                                    Spacer()
                                    copyButton(entry.result, id: entry.id.uuidString)
                                }
                                .padding(.vertical, 6)
                                .padding(.horizontal, 10)
                                Divider()
                            }
                        }
                    }
                }
                .padding()
            }
            .navigationTitle("Calculator")
        }
    }
}
