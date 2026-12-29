export const MOVE_EXPLANATIONS = {
    "R":  "Right face clockwise (90°)",
    "R'": "Right face counter-clockwise (90°)",
    "R2": "Right face 180° rotation",
    "L":  "Left face clockwise (90°)",
    "L'": "Left face counter-clockwise (90°)",
    "L2": "Left face 180° rotation",
    "U":  "Up (yellow) face clockwise (90°)",
    "U'": "Up (yellow) face counter-clockwise (90°)",
    "U2": "Up (yellow) face 180° rotation",
    "D":  "Down (white) face clockwise (90°)",
    "D'": "Down (white) face counter-clockwise (90°)",
    "D2": "Down (white) face 180° rotation",
    "F":  "Front (green) face clockwise (90°)",
    "F'": "Front (green) face counter-clockwise (90°)",
    "F2": "Front (green) face 180° rotation",
    "B":  "Back (blue) face clockwise (90°)",
    "B'": "Back (blue) face counter-clockwise (90°)",
    "B2": "Back (blue) face 180° rotation"
};

export const STAGES = ["White Cross", "First Layer", "Middle Layer", "Last Layer"];
const FACE_LETTERS = ["U", "R", "F", "D", "L", "B"];

export function invertMove(move) {
    if (move.endsWith("2")) return move;
    if (move.endsWith("'")) return move.slice(0, -1);
    return `${move}'`;
}

export class SolverUIController {
    /**
     * @param {Object} hooks
     * @param {Function} hooks.resetCube - Resets both WASM and Three.js cubes
     * @param {Function} hooks.applyScramble - Applies scramble string to WASM and animates on Three.js
     * @param {Function} hooks.solveScrambleJson - Calls WASM solver and returns JSON string
     * @param {Function} hooks.applyLogicalMove - Applies a single move to the WASM logical cube: (move) => void
     * @param {Function} hooks.animateMove - Animates a single move on Three.js: (move, durationMs) => Promise
     * @param {Function} hooks.enqueue - Serializes async operations on the cube queue: (fn) => Promise
     * @param {Function} [hooks.onBusyChange] - Optional callback when busy state changes: (isBusy) => void
     */
    constructor(hooks) {
        this.hooks = hooks;

        this.steps = [];
        this.currentIndex = 0;
        this.completedCount = 0;
        this.speed = 1.0;
        this.baseDurationMs = 250;
        //Playing says whether the solution is gettign executed
        this.isPlaying = false;
        this.isPaused = false;
        //Busy says whether an individual operation is performed
        this.isBusy = false;

        this.moveTimesMs = [];
        this.activeRunStart = null;
        this.totalElapsedMs = 0;

        this.dom = this.queryDom();
        this.bindEvents();
        this.refreshUI();
    }

    queryDom() {
        return {
            btnSolve: document.getElementById("btnSolve"),
            btnScrambleSolve: document.getElementById("btnScrambleSolve"),
            btnReset: document.getElementById("btnReset"),
            btnPlay: document.getElementById("btnPlay"),
            btnPause: document.getElementById("btnPause"),
            btnResume: document.getElementById("btnResume"),
            btnPrev: document.getElementById("btnPrev"),
            btnNext: document.getElementById("btnNext"),
            btnRestart: document.getElementById("btnRestart"),
            speedSlider: document.getElementById("speedSlider"),
            speedLabel: document.getElementById("speedLabel"),
            presets: Array.from(document.querySelectorAll(".preset")),
            stageBadge: document.getElementById("stageBadge"),
            scrambleText: document.getElementById("scrambleText"),
            progressCounter: document.getElementById("progressCounter"),
            progressPct: document.getElementById("progressPct"),
            progressBarFill: document.getElementById("progressBarFill"),
            currentMoveVal: document.getElementById("currentMoveVal"),
            nextMoveVal: document.getElementById("nextMoveVal"),
            moveMeaning: document.getElementById("moveMeaning"),
            stageItems: Array.from(document.querySelectorAll("#stageList li")),
            statMoves: document.getElementById("statMoves"),
            statTotalTime: document.getElementById("statTotalTime"),
            statAvgTime: document.getElementById("statAvgTime"),
            statFastest: document.getElementById("statFastest"),
            moveSequenceList: document.getElementById("moveSequenceList")
        };
    }

    setBusy(busy) {
        this.isBusy = busy;
        if (typeof this.hooks.onBusyChange === "function") {
            this.hooks.onBusyChange(busy);
        }
        this.refreshUI();
    }

    getDurationMs() {
        return Math.max(40, Math.round(this.baseDurationMs / this.speed));
    }

    setSpeed(val) {
        this.speed = Math.max(0.25, val);
        const clean = Number(this.speed.toFixed(2));
        this.dom.speedLabel.textContent = `${clean}x`;
        this.dom.speedSlider.value = String(clean);
        this.dom.presets.forEach((btn) => {
            btn.classList.toggle("active", parseFloat(btn.dataset.speed) === clean);
        });
    }

    solveCurrentScramble(scramble) {
        const normalizedScramble = (scramble || "").trim();

        if (!normalizedScramble) {
            console.warn("No scramble moves recorded.");
            return;
        }

        this.isPlaying = false;
        this.isPaused = false;
        this.activeRunStart = null;

        this.hooks.enqueue(async () => {
            this.setBusy(true);

            try {
                // Generate the complete solution for the current scramble
                const rawJson = this.hooks.solveScrambleJson(normalizedScramble);
                const parsed = JSON.parse(rawJson);

                // Populate the solution steps
                this.steps = Array.isArray(parsed.steps) ? parsed.steps : [];

                // Reset playback statistics
                this.currentIndex = 0;
                this.completedCount = 0;
                this.moveTimesMs = [];
                this.totalElapsedMs = 0;

                // Display the scramble
                this.dom.scrambleText.textContent =
                    `Scramble: ${normalizedScramble}`;

                // Render all solution moves
                this.renderMoveList();

                // Start playback
                this.isPlaying = this.steps.length > 0;
                this.isPaused = false;

                this.activeRunStart = this.steps.length > 0
                    ? performance.now()
                    : null;

                this.setBusy(false);

                await this.playbackLoop();

            } catch (error) {
                this.isPlaying = false;
                this.isPaused = false;
                this.activeRunStart = null;
                this.setBusy(false);

                console.error("Failed to solve current scramble:", error);
            }
        });
    }

    generateScramble(length = 16) {
        const mods = ["", "'", "2"];
        const moves = [];
        let lastFace = "";
        for (let i = 0; i < length; i++) {
            let face = FACE_LETTERS[Math.floor(Math.random() * FACE_LETTERS.length)];
            while (face === lastFace) {
                face = FACE_LETTERS[Math.floor(Math.random() * FACE_LETTERS.length)];
            }
            lastFace = face;
            const mod = mods[Math.floor(Math.random() * mods.length)];
            moves.push(`${face}${mod}`);
        }
        return moves.join(" ");
    }

    scrambleAndSolve() {
        this.isPlaying = false;
        this.isPaused = false;
        this.activeRunStart = null;

        const scramble = this.generateScramble(16);
        this.dom.scrambleText.textContent = `Scramble: ${scramble}`;

        this.hooks.enqueue(async () => {
            this.setBusy(true);
            await this.hooks.resetCube();

            const scrambleSpeedMs = Math.max(45, Math.round(130 / this.speed));
            await this.hooks.applyScramble(scramble, scrambleSpeedMs);

            const rawJson = this.hooks.solveScrambleJson(scramble);
            const parsed = JSON.parse(rawJson);

            this.steps = Array.isArray(parsed.steps) ? parsed.steps : [];
            this.currentIndex = 0;
            this.completedCount = 0;
            this.moveTimesMs = [];
            this.totalElapsedMs = 0;
            this.activeRunStart = performance.now();

            this.renderMoveList();
            this.isPlaying = true;
            this.isPaused = false;
            this.setBusy(false);

            await this.playbackLoop();
        });
    }

    resetAll() {
        this.isPlaying = false;
        this.isPaused = false;
        this.activeRunStart = null;

        this.hooks.enqueue(async () => {
            this.setBusy(true);
            await this.hooks.resetCube();

            this.steps = [];
            this.currentIndex = 0;
            this.completedCount = 0;
            this.moveTimesMs = [];
            this.totalElapsedMs = 0;

            this.dom.scrambleText.textContent = "Scramble: —";
            this.dom.moveSequenceList.innerHTML = `<span class="muted">No solution generated yet.</span>`;
            this.setBusy(false);
        });
    }

    restartSequence() {
        if (this.steps.length === 0) return;
        this.isPlaying = false;
        this.isPaused = false;
        this.activeRunStart = null;

        const currentScramble = this.dom.scrambleText.textContent.replace(/^Scramble:\s*/, "").trim();

        this.hooks.enqueue(async () => {
            this.setBusy(true);
            await this.hooks.resetCube();
            if (currentScramble && currentScramble !== "—") {
                await this.hooks.applyScramble(currentScramble, 0);
            }

            this.currentIndex = 0;
            this.completedCount = 0;
            this.moveTimesMs = [];
            this.totalElapsedMs = 0;
            this.setBusy(false);
        });
    }

    play() {
        if (this.steps.length === 0 || this.isBusy) return;
        if (this.completedCount >= this.steps.length) {
            this.restartSequence();
        }
        this.hooks.enqueue(async () => {
            this.isPlaying = true;
            this.isPaused = false;
            this.activeRunStart = performance.now();
            this.refreshUI();
            await this.playbackLoop();
        });
    }

    pause() {
        if (!this.isPlaying) return;
        this.isPlaying = false;
        this.isPaused = true;
        if (this.activeRunStart !== null) {
            this.totalElapsedMs += performance.now() - this.activeRunStart;
            this.activeRunStart = null;
        }
        this.refreshUI();
    }

    resume() {
        if (!this.isPaused || this.completedCount >= this.steps.length) return;
        this.hooks.enqueue(async () => {
            this.isPaused = false;
            this.isPlaying = true;
            this.activeRunStart = performance.now();
            this.refreshUI();
            await this.playbackLoop();
        });
    }

    stepNext() {
        if (this.steps.length === 0 || this.isPlaying || this.isBusy || this.completedCount >= this.steps.length) {
            return;
        }
        this.hooks.enqueue(async () => {
            await this.runSingleStep(this.currentIndex, false);
        });
    }

    stepPrevious() {
        if (this.steps.length === 0 || this.isPlaying || this.isBusy || this.completedCount <= 0) {
            return;
        }
        this.hooks.enqueue(async () => {
            this.setBusy(true);
            const targetIdx = this.completedCount - 1;
            const inverse = invertMove(this.steps[targetIdx].move);
            if (typeof this.hooks.applyLogicalMove === "function") {
                this.hooks.applyLogicalMove(inverse);
            }
            await this.hooks.animateMove(inverse, this.getDurationMs());
            this.completedCount = targetIdx;
            this.currentIndex = targetIdx;
            this.setBusy(false);
        });
    }

    async playbackLoop() {
        while (this.isPlaying && !this.isPaused && this.completedCount < this.steps.length) {
            await this.runSingleStep(this.currentIndex, true);
        }

        if (this.completedCount >= this.steps.length) {
            this.isPlaying = false;
            this.isPaused = false;
            if (this.activeRunStart !== null) {
                this.totalElapsedMs += performance.now() - this.activeRunStart;
                this.activeRunStart = null;
            }
            this.refreshUI();
        }
    }

    async runSingleStep(idx, recordTiming) {
        const step = this.steps[idx];
        if (!step) return;

        this.currentIndex = idx;
        this.setBusy(true);

        if (typeof this.hooks.applyLogicalMove === "function") {
            this.hooks.applyLogicalMove(step.move);
        }

        const durationMs = this.getDurationMs();
        const start = performance.now();
        await this.hooks.animateMove(step.move, durationMs);
        const elapsed = performance.now() - start;

        if (recordTiming) {
            this.moveTimesMs.push(elapsed);
        }

        this.completedCount = idx + 1;
        this.currentIndex = Math.min(idx + 1, this.steps.length);
        this.setBusy(false);
    }

    renderMoveList() {
        this.dom.moveSequenceList.innerHTML = "";
        this.steps.forEach((step, idx) => {
            const chip = document.createElement("span");
            chip.className = "move-token";
            chip.dataset.idx = String(idx);
            chip.title = `${step.stage} — ${MOVE_EXPLANATIONS[step.move] || step.move}`;
            chip.textContent = step.move;
            this.dom.moveSequenceList.appendChild(chip);
        });
    }

    refreshUI() {
        const total = this.steps.length;
        const done = this.completedCount;
        const pct = total > 0 ? Math.round((done / total) * 100) : 0;

        this.dom.progressCounter.textContent = `${done} / ${total} moves completed`;
        this.dom.progressPct.textContent = `${pct}%`;
        this.dom.progressBarFill.style.width = `${pct}%`;

        const active = this.steps[this.currentIndex] || null;
        const next = this.steps[this.currentIndex + 1] || null;

        this.dom.currentMoveVal.textContent = active
            ? active.move
            : (total > 0 && done === total ? "Done" : "—");
        this.dom.nextMoveVal.textContent = next ? next.move : "—";

        if (active) {
            const meaning = MOVE_EXPLANATIONS[active.move] || active.move;
            this.dom.moveMeaning.innerHTML = `<strong>${active.move}</strong> — ${meaning}`;
            this.dom.stageBadge.textContent = `Stage: ${active.stage}`;
            this.updateStageHighlights(active.stage, false);
        } else if (total > 0 && done === total) {
            this.dom.moveMeaning.textContent = "Solution complete across all stages.";
            this.dom.stageBadge.textContent = "Stage: Solved";
            this.updateStageHighlights(null, true);
        } else {
            this.dom.moveMeaning.innerHTML =
                `Click <strong>Scramble &amp; Solve</strong> to solve the cube, or use the keyboard:<br>
                <strong>Keyboard Controls</strong>
            <ul>
                <li><code>r</code> / <code>R</code> – Right face clockwise / counterclockwise</li>
                <li><code>l</code> / <code>L</code> – Left face clockwise / counterclockwise</li>
                <li><code>u</code> / <code>U</code> – Upper face clockwise / counterclockwise</li>
                <li><code>d</code> / <code>D</code> – Down face clockwise / counterclockwise</li>
                <li><code>f</code> / <code>F</code> – Front face clockwise / counterclockwise</li>
                <li><code>b</code> / <code>B</code> – Back face clockwise / counterclockwise</li>
                <li><code>s</code> – Apply scramble</li>
                <li><code>x</code> – Solve cube</li>
                <li><code>0</code> – Reset cube</li>
            </ul>`;
            this.dom.stageBadge.textContent = "Stage: Ready";
            this.updateStageHighlights(null, false);
        }

        const tokens = this.dom.moveSequenceList.querySelectorAll(".move-token");
        tokens.forEach((tok) => {
            const idx = Number(tok.dataset.idx);
            tok.classList.remove("done", "current", "upcoming");
            if (idx < done) {
                tok.classList.add("done");
            } else if (idx === this.currentIndex && done < total) {
                tok.classList.add("current");
                tok.scrollIntoView({ block: "nearest", behavior: "smooth" });
            } else if (idx > this.currentIndex) {
                tok.classList.add("upcoming");
            }
        });

        this.dom.statMoves.textContent = String(total);
        const liveMs = this.totalElapsedMs +
            (this.activeRunStart !== null ? (performance.now() - this.activeRunStart) : 0);
        this.dom.statTotalTime.textContent = `${(liveMs / 1000).toFixed(2)}s`;

        if (this.moveTimesMs.length > 0) {
            const sum = this.moveTimesMs.reduce((a, b) => a + b, 0);
            const avg = Math.round(sum / this.moveTimesMs.length);
            const fastest = Math.round(Math.min(...this.moveTimesMs));
            this.dom.statAvgTime.textContent = `${avg} ms`;
            this.dom.statFastest.textContent = `${fastest} ms`;
        } else {
            this.dom.statAvgTime.textContent = "0 ms";
            this.dom.statFastest.textContent = "—";
        }

        const hasSteps = total > 0;
        const finished = hasSteps && done >= total;
        this.dom.btnPlay.disabled = !hasSteps || this.isPlaying || this.isBusy;
        this.dom.btnPause.disabled = !this.isPlaying;
        this.dom.btnResume.disabled = !this.isPaused || finished;
        this.dom.btnPrev.disabled = !hasSteps || this.isPlaying || this.isBusy || done <= 0;
        this.dom.btnNext.disabled = !hasSteps || this.isPlaying || this.isBusy || finished;
        this.dom.btnRestart.disabled = !hasSteps || this.isBusy;
    }

    updateStageHighlights(activeStage, allDone) {
        const activeIdx = activeStage ? STAGES.indexOf(activeStage) : -1;
        this.dom.stageItems.forEach((li) => {
            const idx = STAGES.indexOf(li.dataset.stage);
            li.classList.remove("active", "done");
            if (allDone || (activeIdx >= 0 && idx < activeIdx)) {
                li.classList.add("done");
            } else if (activeIdx >= 0 && idx === activeIdx) {
                li.classList.add("active");
            }
        });
    }

    bindEvents() {
        this.dom.btnSolve.addEventListener("click",() => {
            const scramble=this.hooks.getCurrentScramble();
            this.solveCurrentScramble(scramble)});
        this.dom.btnScrambleSolve.addEventListener("click", () => this.scrambleAndSolve());
        this.dom.btnReset.addEventListener("click", () => this.resetAll());
        this.dom.btnPlay.addEventListener("click", () => this.play());
        this.dom.btnPause.addEventListener("click", () => this.pause());
        this.dom.btnResume.addEventListener("click", () => this.resume());
        this.dom.btnPrev.addEventListener("click", () => this.stepPrevious());
        this.dom.btnNext.addEventListener("click", () => this.stepNext());
        this.dom.btnRestart.addEventListener("click", () => this.restartSequence());

        this.dom.speedSlider.addEventListener("input", (e) => {
            this.setSpeed(parseFloat(e.target.value));
        });

        this.dom.presets.forEach((btn) => {
            btn.addEventListener("click", () => this.setSpeed(parseFloat(btn.dataset.speed)));
        });
    }
}
