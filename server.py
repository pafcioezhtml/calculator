import subprocess
from fastapi import FastAPI, Query

app = FastAPI()


@app.get("/calc")
def calc(expr: str = Query(...)):
    result = subprocess.run(["./calc", expr], capture_output=True, text=True)
    if result.returncode != 0:
        return {"error": result.stderr.strip() or "calculation failed"}
    return {"result": result.stdout.strip()}


if __name__ == "__main__":
    import uvicorn
    uvicorn.run(app, host="0.0.0.0", port=8000)
