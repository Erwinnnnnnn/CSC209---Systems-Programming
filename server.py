from flask import Flask, request, jsonify
from flask_cors import CORS
import subprocess
import os

app = Flask(__name__)
CORS(app, origins=["https://montecarlo.erwinzhang.com"])

BINARY = "/app/a3/montecarlo"
BOOTSTRAP_INPUT = "data/input.txt"

MAX_WORKERS = 16
MAX_JOBS = 1000
MAX_TRIALS = 10_000_000


def validate_int(value, name, min_val=1, max_val=None):
    try:
        v = int(value)
    except (TypeError, ValueError):
        raise ValueError(f"{name} must be an integer")
    if v < min_val:
        raise ValueError(f"{name} must be at least {min_val}")
    if max_val is not None and v > max_val:
        raise ValueError(f"{name} must be at most {max_val}")
    return v


@app.route("/run", methods=["POST"])
def run():
    data = request.get_json(force=True)

    mode = data.get("mode", "")
    if mode not in ("pi", "bootstrap"):
        return jsonify({"error": "mode must be 'pi' or 'bootstrap'"}), 400

    try:
        workers = validate_int(data.get("workers", 4), "workers", 1, MAX_WORKERS)
        jobs    = validate_int(data.get("jobs", 16),    "jobs",    1, MAX_JOBS)
        trials  = validate_int(data.get("trials", 10000), "trials", 1, MAX_TRIALS)
    except ValueError as e:
        return jsonify({"error": str(e)}), 400

    if mode == "pi":
        cmd = [BINARY, "pi", "-w", str(workers), "-j", str(jobs), "-t", str(trials)]
    else:
        cmd = [BINARY, "bootstrap", BOOTSTRAP_INPUT, "-w", str(workers), "-j", str(jobs), "-t", str(trials)]

    try:
        result = subprocess.run(
            cmd,
            capture_output=True,
            text=True,
            timeout=30,
            cwd="/app/a3"
        )
    except subprocess.TimeoutExpired:
        return jsonify({"error": "Simulation timed out (30s limit)"}), 504
    except Exception as e:
        return jsonify({"error": f"Execution error: {str(e)}"}), 500

    if result.returncode != 0:
        return jsonify({"error": result.stderr or "Unknown error"}), 500

    return jsonify({"output": result.stdout})


@app.route("/health", methods=["GET"])
def health():
    return jsonify({"status": "ok"})

@app.route("/debug", methods=["GET"])
def debug():
    import os
    return jsonify({
        "cwd": os.getcwd(),
        "a3_contents": os.listdir("/app/a3"),
        "data_contents": os.listdir("/app/a3/data") if os.path.exists("/app/a3/data") else "MISSING",
        "input_exists": os.path.exists("/app/a3/data/input.txt"),
    })


if __name__ == "__main__":
    port = int(os.environ.get("PORT", 8080))
    app.run(host="0.0.0.0", port=port)
