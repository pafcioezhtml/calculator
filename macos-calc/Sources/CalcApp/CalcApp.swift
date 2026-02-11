import SwiftUI
import AppKit

@main
struct CalcApp: App {
    @NSApplicationDelegateAdaptor(AppDelegate.self) var delegate

    var body: some Scene {
        WindowGroup {
            ContentView()
        }
        .defaultSize(width: 520, height: 500)
    }
}

class AppDelegate: NSObject, NSApplicationDelegate {
    func applicationWillFinishLaunching(_ notification: Notification) {
        NSApplication.shared.setActivationPolicy(.regular)
    }

    func applicationDidFinishLaunching(_ notification: Notification) {
        NSApplication.shared.applicationIconImage = Self.makeIcon()
        NSApplication.shared.activate(ignoringOtherApps: true)
    }

    static func makeIcon() -> NSImage {
        let size: CGFloat = 512
        let img = NSImage(size: NSSize(width: size, height: size))
        img.lockFocus()
        guard let ctx = NSGraphicsContext.current?.cgContext else {
            img.unlockFocus(); return img
        }

        // Rounded-rect background with blue-to-indigo gradient
        let bounds = CGRect(x: 0, y: 0, width: size, height: size)
        let bgPath = CGPath(roundedRect: bounds.insetBy(dx: 20, dy: 20),
                            cornerWidth: 90, cornerHeight: 90, transform: nil)
        ctx.addPath(bgPath)
        ctx.clip()
        let colors = [
            CGColor(red: 0.25, green: 0.50, blue: 0.95, alpha: 1),
            CGColor(red: 0.40, green: 0.20, blue: 0.85, alpha: 1),
        ]
        if let grad = CGGradient(colorsSpace: CGColorSpaceCreateDeviceRGB(),
                                 colors: colors as CFArray, locations: [0, 1]) {
            ctx.drawLinearGradient(grad, start: CGPoint(x: 0, y: size),
                                  end: CGPoint(x: size, y: 0), options: [])
        }

        // Subtle display rectangle at the top
        ctx.setFillColor(CGColor(red: 1, green: 1, blue: 1, alpha: 0.15))
        let display = CGRect(x: 80, y: 310, width: size - 160, height: 100)
        let displayPath = CGPath(roundedRect: display, cornerWidth: 16, cornerHeight: 16, transform: nil)
        ctx.addPath(displayPath)
        ctx.fillPath()

        // "42" text in display
        let displayAttrs: [NSAttributedString.Key: Any] = [
            .font: NSFont.monospacedSystemFont(ofSize: 64, weight: .bold),
            .foregroundColor: NSColor.white,
        ]
        let displayStr = NSAttributedString(string: "= 42", attributes: displayAttrs)
        displayStr.draw(at: NSPoint(x: 155, y: 325))

        // 3x3 grid of button circles
        let buttonColor = CGColor(red: 1, green: 1, blue: 1, alpha: 0.25)
        let accentColor = CGColor(red: 1, green: 0.75, blue: 0.25, alpha: 0.9)
        let btnRadius: CGFloat = 30
        let gridX: [CGFloat] = [145, 256, 367]
        let gridY: [CGFloat] = [220, 150, 80]

        for (row, y) in gridY.enumerated() {
            for (col, x) in gridX.enumerated() {
                let isAccent = col == 2
                ctx.setFillColor(isAccent ? accentColor : buttonColor)
                let r = CGRect(x: x - btnRadius, y: y - btnRadius,
                               width: btnRadius * 2, height: btnRadius * 2)
                ctx.fillEllipse(in: r)

                // Labels on buttons
                let labels = [
                    ["7", "8", "+"],
                    ["4", "5", "="],
                    ["1", "2", "!"],
                ]
                let labelAttrs: [NSAttributedString.Key: Any] = [
                    .font: NSFont.systemFont(ofSize: row == 2 && col == 2 ? 30 : 26,
                                             weight: .semibold),
                    .foregroundColor: isAccent ? NSColor.black.withAlphaComponent(0.8)
                                               : NSColor.white,
                ]
                let label = NSAttributedString(string: labels[row][col], attributes: labelAttrs)
                let labelSize = label.size()
                label.draw(at: NSPoint(x: x - labelSize.width / 2,
                                       y: y - labelSize.height / 2))
            }
        }

        img.unlockFocus()
        return img
    }
}
