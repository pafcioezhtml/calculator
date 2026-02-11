# Calculator

A multi-platform calculator powered by a C++ engine with arbitrary-precision integer arithmetic (BigInt). Three frontends: React web app, native macOS, and native iOS.

## Features

**Operators:** `+` `-` `*` `/` `%` `**` (power) `!` (factorial) `++` `--`

**Functions:** `sin` `cos` `tan` `sqrt` `abs` `log` `exp`

**Constants:** `pi` `e`

**BigInt:** Integer expressions use arbitrary-precision arithmetic — try `100!` or `2**1000`.

## Project Structure

```
calc.cpp              C++ engine (BigInt, parser, evaluator)
Dockerfile            Interactive calculator in a container
server.py             FastAPI server — bridges calc binary to the web frontend
frontend/             React + Material-UI web app
macos-calc/           Native macOS app (SwiftUI + Swift Package Manager)
ios-calc/             Native iOS app (SwiftUI + Xcode project)
test_server.py        41 pytest tests against the HTTP API
test.sh               Shell-based regression tests against the binary
```

## Docker

No dependencies needed — just Docker.

```bash
docker build -t calc .
docker run -it calc
```

```
Calculator (type 'quit' to exit)
Supports: + - * / % ** ! sin cos tan sqrt abs log exp pi e

> 100!
93326215443944152681699238856266700490715968264381621468...
> quit
```

## Web App

Requires Python 3 and Node.js.

```bash
# Build the C++ engine
g++ -std=c++17 -O2 -o calc calc.cpp

# Start the API server
pip install fastapi uvicorn
python server.py

# Start the React frontend (in another terminal)
cd frontend && npm install && npm start
```

Open http://localhost:3000.

## macOS App

Requires Swift 5.9+ (Xcode CLT or full Xcode). No Xcode project needed.

```bash
cd macos-calc
swift run CalcApp
```

To install as a standalone app:

```bash
swift build -c release

# Assemble .app bundle (binary + icon + Info.plist already in repo)
cp -r CalcApp.app /Applications/
```

## iOS App

Requires Xcode 15+.

```bash
open ios-calc/CalcApp.xcodeproj
```

1. Select your **Team** under Signing & Capabilities
2. Connect your iPhone via USB
3. Select the device and press **Run** (Cmd+R)

With a free Apple ID, the app expires after 7 days and needs re-deploying.

## Architecture

The web frontend calls the C++ binary via a Python HTTP server. The native macOS and iOS apps link the C++ engine directly through a C bridging layer (`calc_eval()`), with no subprocess overhead.

```
                          ┌─ React frontend (port 3000)
calc.cpp ─── server.py ───┘
calc.cpp ─── calc_bridge.cpp ─── SwiftUI (macOS)
calc.cpp ─── calc_bridge.cpp ─── SwiftUI (iOS)
```

## Tests

```bash
# Shell tests (against the binary directly)
./test.sh

# Python tests (against the HTTP API — start server.py first)
pip install pytest httpx
pytest test_server.py
```
