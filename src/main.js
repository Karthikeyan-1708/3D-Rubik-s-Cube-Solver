
import * as THREE from 'three';
import "./style.css";
import { OrbitControls } from 'three/addons/controls/OrbitControls.js';
import Cube from './Cubes.js';
import createCubeWasm from './cube_wasm.js';
import { SolverUIController } from './Solver_UI.js';

//Initializing WebAssembly Module
const wasm = await createCubeWasm();
const applyMoveSeq = wasm.cwrap(
    'apply_move_seq',
    null,
    ['string']
);
const runCrossSolver = wasm.cwrap(
    'run_cross_solver',
    'string',
    []
);
const runCornerSolver = wasm.cwrap(
    'run_corner_solver',
    'string',
    []
);
const runMiddleLayerSolver = wasm.cwrap(
    'run_middle_layer_solver',
    'string',
    []
);
const runTopCrossSolver = wasm.cwrap(
    'run_top_cross_solver',
    'string',
    []
);
const runTopCornersSolver = wasm.cwrap(
    'run_top_corners_solver',
    'string',
    []
);
const resetCubeWasm = wasm.cwrap(
    'reset_cube',
    null,
    []
);
const getCubeState = wasm.cwrap(
    'get_cube_state',
    'string',
    []
);
const solveFullCubeJson = wasm.cwrap(
    'solve_full_cube_json',
    'string',
    ['string']
);
const setCubeStateWasm = wasm.cwrap('set_cube_state', 'number', ['string']);
const solveStateJson = wasm.cwrap('solve_state_json', 'string', ['string']);

// Track moves typed via keyboard since last reset/solve
let manualScrambleTokens = [];

const FACES = ["U", "D", "F", "B", "L", "R"];
const scannedFaces = { U: "", D: "", F: "", B: "", L: "", R: "" };
let faceIdx = 0;

const scanModal = document.getElementById("scanModal");
const scanStream = document.getElementById("scanStream");
const scanTitle = document.getElementById("scanFaceTitle");
const scanGrid = document.getElementById("scanGrid");
const btnCapture = document.getElementById("btnCaptureFace");
const btnApplyScan = document.getElementById("btnApplyScan");

function renderScanGrid() {
    scanGrid.textContent = FACES.map(f => `${f}:${scannedFaces[f] || "—"}`).join("  ");
    btnApplyScan.disabled = !FACES.every(f => scannedFaces[f].length === 9);
}

document.getElementById("btnOpenScan").addEventListener("click", () => {
    faceIdx = 0;
    FACES.forEach(f => (scannedFaces[f] = ""));
    scanTitle.textContent = `Scan Face: ${FACES[0]} (1/6)`;
    scanStream.src = "http://localhost:5000/frame";
    scanModal.style.display = "grid";
    renderScanGrid();
});

document.getElementById("btnCloseScan").addEventListener("click", () => {
    scanStream.src = "";
    scanModal.style.display = "none";
});

btnCapture.addEventListener("click", async () => {
    const res = await fetch("http://localhost:5000/capture");
    const data = await res.json();
    if (!res.ok) return alert(data.error);
    scannedFaces[FACES[faceIdx]] = data.stickers.join("");
    faceIdx = (faceIdx + 1) % 6;
    scanTitle.textContent = `Scan Face: ${FACES[faceIdx]} (${faceIdx + 1}/6)`;
    renderScanGrid();
});

btnApplyScan.addEventListener("click", async () => {
    const state = FACES.map(f => scannedFaces[f]).join("");
    const res = await fetch("http://localhost:5000/validate", {
        method: "POST",
        headers: { "Content-Type": "application/json" },
        body: JSON.stringify({ state })
    });
    const data = await res.json();
    if (!data.valid) return alert(data.error);

    solverUI.hooks.enqueue(async () => {
        clearScrambleHistory();
        setCubeStateWasm(state);
        rubik.setStateColors(state);
        solverUI.steps = [];
        solverUI.currentIndex = 0;
        solverUI.completedCount = 0;
        solverUI.dom.scrambleText.textContent = "Scramble: Scanned (ready to Solve)";
        solverUI.refreshUI();
        scanStream.src = "";
        scanModal.style.display = "none";
    });
});


function recordScrambleMoves(seqString) {
    const tokens = seqString.trim().split(/\s+/).filter(Boolean);
    manualScrambleTokens.push(...tokens);
}

function clearScrambleHistory() {
    manualScrambleTokens = [];
}

//const testMoves = Module.cwrap("test_moves", null, []);


//Scene,Camera,Renderer,Lighting
const container = document.getElementById('viewportContainer');
const fullscreenBtn = document.getElementById("btnFullscreen");
let previousWidth = container.clientWidth;
let previousHeight = container.clientHeight;
const scene = new THREE.Scene();
scene.background= new THREE.Color(0x10131b);

const width = container.clientWidth || window.innerWidth;
const height = container.clientHeight || window.innerHeight;

//Camera
const camera = new THREE.PerspectiveCamera(45, width / height, 0.1, 100);
camera.position.set(5, 4, 6);
camera.lookAt(0, 0, 0);

//Renderer
const renderer = new THREE.WebGLRenderer({ antialias: true });
renderer.setSize(width, height);
renderer.setPixelRatio(Math.min(window.devicePixelRatio, 2));

renderer.shadowMap.enabled = true;
renderer.shadowMap.type = THREE.PCFShadowMap;
renderer.outputColorSpace = THREE.SRGBColorSpace;
renderer.toneMapping = THREE.ACESFilmicToneMapping;
renderer.toneMappingExposure = 1.2;
container.appendChild(renderer.domElement);

//Lighting
//1.Ambient Lighting
const ambient=new THREE.AmbientLight(0xffffff,1.5);
scene.add(ambient);

//2.Directional Lighting
const directional=new THREE.DirectionalLight(0xffffff,3);
directional.position.set(5,8,6);
directional.castShadow=true;
scene.add(directional);

//3.Fill Lighting
const fill= new THREE.DirectionalLight(0xffffff,0.3);
fill.position.set(-5,3,-5);
scene.add(fill);

//Creating Rubik's Cube
const rubik=new Cube(scene);

//Move Mapping

function getMoveSpecs(move) {
    const map = {
        "R":  [['x', 1, -Math.PI / 2]],
        "R'": [['x', 1,  Math.PI / 2]],
        "R2": [['x', 1,  Math.PI]],

        "L":  [['x', -1,  Math.PI / 2]],
        "L'": [['x', -1, -Math.PI / 2]],
        "L2": [['x', -1,  Math.PI]],

        "U":  [['y', 1, -Math.PI / 2]],
        "U'": [['y', 1,  Math.PI / 2]],
        "U2": [['y', 1,  Math.PI]],

        "D":  [['y', -1,  Math.PI / 2]],
        "D'": [['y', -1, -Math.PI / 2]],
        "D2": [['y', -1,  Math.PI]],

        "F":  [['z', 1, -Math.PI / 2]],
        "F'": [['z', 1,  Math.PI / 2]],
        "F2": [['z', 1,  Math.PI]],

        "B":  [['z', -1,  Math.PI / 2]],
        "B'": [['z', -1, -Math.PI / 2]],
        "B2": [['z', -1,  Math.PI]]
    };

    return map[move] || [];
}


// 6. Promise Queue

let queuePromise = Promise.resolve();

// 7. Animate One Move

async function animateMove(move, durationMs = 220) {
    const specs = getMoveSpecs(move);
    for (const [axis, layer, angle] of specs) {
        await rubik.rotateFace(axis, layer, angle, durationMs);
    }
}

const solverUI = new SolverUIController({
    enqueue: (fn) => {
        queuePromise = queuePromise.then(fn).catch((err) => {
            console.error(err);
            solverUI.setBusy(false);
        });
        return queuePromise;
    },
    resetCube: () => {
        resetCubeWasm();
        rubik.resetCube();
        clearScrambleHistory();
        console.log("Both cubes reset!");
    },
    applyScramble: async (seq, durationMs) => {
        clearScrambleHistory();
        recordScrambleMoves(seq);
        applyMoveSeq(seq);
        if (durationMs > 0) {
            for (const m of seq.trim().split(/\s+/).filter(Boolean)) {
                await animateMove(m, durationMs);
            }
        }
    },
    solveScrambleJson: (seq) => solveFullCubeJson(seq),
    getCurrentScramble: () => manualScrambleTokens.join(" "),
    applyLogicalMove: (move) => applyMoveSeq(move),
    animateMove: (move, durationMs) => animateMove(move, durationMs)
});

const oldBtnSolve = document.getElementById("btnSolve");
const btnSolve = oldBtnSolve.cloneNode(true);
oldBtnSolve.replaceWith(btnSolve);
solverUI.dom.btnSolve = btnSolve;

btnSolve.addEventListener("click", () => {
    const isScanned = solverUI.dom.scrambleText.textContent.startsWith("Scramble: Scanned");
    if (!isScanned) {
        return solverUI.solveCurrentScramble(manualScrambleTokens.join(" "));
    }   

    const state = getCubeState();
    const parsed = JSON.parse(solveStateJson(state));
    solverUI.steps = parsed.steps || [];
    solverUI.currentIndex = 0;
    solverUI.completedCount = 0;
    solverUI.moveTimesMs = [];
    solverUI.totalElapsedMs = 0;
    solverUI.activeRunStart = performance.now();
    solverUI.renderMoveList();
    solverUI.play();
});

// 8. Play a Sequence

function playMoveSequence(seqString, syncCpp = false) {
    const tokens = seqString.trim().split(/\s+/).filter(Boolean);
    queuePromise = queuePromise.then(async () => {
        for (const move of tokens) {
            // Update the logical C++ cube
            if (syncCpp) {
                applyMoveSeq(move);
            }
            // Animate the Three.js cube
            await animateMove(move);
        }
    });
    return queuePromise;
}

/*// 9. Solve Cross and Corners

function solveCross() {
    queuePromise = queuePromise.then(async () => {
        // Get solution from C++
        const solutionMoves = runCrossSolver();
        console.log("Cross Solver moves:", solutionMoves);
        console.log("Cube state:", getCubeState());
        console.log("Cross moves:", solutionMoves);
        // C++ has already applied these moves.
        // Therefore, only animate them in Three.js.
        const tokens = solutionMoves.trim().split(/\s+/).filter(Boolean);
        for (const move of tokens) {
            await animateMove(move);
        }
        console.log("C++ cube state:", getCubeState());
    });
    return queuePromise;
}

function solveDownCorners() {
    queuePromise = queuePromise.then(async () => {
        // Get solution from C++
        const solutionMoves = runCornerSolver();
        console.log("Corner Solver moves:", solutionMoves);
        console.log("Cube state:", getCubeState());
        console.log("Corner moves:", solutionMoves);
        // C++ has already applied these moves.
        // Therefore, only animate them in Three.js.
        const tokens = solutionMoves.trim().split(/\s+/).filter(Boolean);
        for (const move of tokens) {
            await animateMove(move);
        }
        console.log("C++ cube state:", getCubeState());
    });
    return queuePromise;
}

//10. Solve Middle Layer
function solveMiddleLayer() {
    queuePromise = queuePromise.then(async () => {
        // Get solution from C++
        const solutionMoves = runMiddleLayerSolver();
        console.log("Middle Layer Solver moves:", solutionMoves);
        console.log("Cube state:", getCubeState());
        console.log("Middle Layer moves:", solutionMoves);
        // C++ has already applied these moves.
        // Therefore, only animate them in Three.js.
        const tokens = solutionMoves.trim().split(/\s+/).filter(Boolean);
        for (const move of tokens) {
            await animateMove(move);
        }
        console.log("C++ cube state:", getCubeState());
    });
    return queuePromise;
}

//11.Top Cross and Top Corners
function solveTopCross() {
    queuePromise = queuePromise.then(async () => {
        // Get solution from C++
        const solutionMoves = runTopCrossSolver();
        console.log("Top Cross Solver moves:", solutionMoves);
        console.log("Cube state:", getCubeState());
        console.log("Top Cross Solver moves:", solutionMoves);
        // C++ has already applied these moves.
        // Therefore, only animate them in Three.js.
        const tokens = solutionMoves.trim().split(/\s+/).filter(Boolean);
        for (const move of tokens) {
            await animateMove(move);
        }
        console.log("C++ cube state:", getCubeState());
    });
    return queuePromise;
}

function solveTopCorners() {
    queuePromise = queuePromise.then(async () => {
        // Get solution from C++
        const solutionMoves = runTopCornersSolver();
        console.log("Top Corner Solver moves:", solutionMoves);
        console.log("Cube state:", getCubeState());
        console.log("Top Corner Solver moves:", solutionMoves);
        // C++ has already applied these moves.
        // Therefore, only animate them in Three.js.
        const tokens = solutionMoves.trim().split(/\s+/).filter(Boolean);
        for (const move of tokens) {
            await animateMove(move);
        }
        console.log("C++ cube state:", getCubeState());
    });
    return queuePromise;
}

// 12. Reset Both Cubes

function resetAll() {
    queuePromise = queuePromise.then(() => {
        resetCubeWasm();
        rubik.resetCube();
        console.log("Both cubes reset!");
    });
    return queuePromise;
}*/

function runStageSequence(solverFn, label) {
    queuePromise = queuePromise.then(async () => {
        const solutionMoves = solverFn();
        console.log(`${label} moves:`, solutionMoves);
        console.log("C++ cube state:", getCubeState());
        const tokens = solutionMoves.trim().split(/\s+/).filter(Boolean);
        for (const move of tokens) {
            await animateMove(move, solverUI.getDurationMs());
        }
    });
    return queuePromise;
}

window.addEventListener('keydown', (event) => {
    if (event.repeat) return;

    const moves = {
        'r': "R",  'R': "R'",
        'l': "L",  'L': "L'",
        'u': "U",  'U': "U'",
        'd': "D",  'D': "D'",
        'f': "F",  'F': "F'",
        'b': "B",  'B': "B'"
    };

    if (moves[event.key]) {
        const move = moves[event.key];
        recordScrambleMoves(move);
        playMoveSequence(moves[event.key], true);
    } else if (event.key === 's') {
        const scramble = "R U2 F' D L2 B";
        recordScrambleMoves(scramble);
        playMoveSequence(scramble, true);
    } else if (event.key === 'c') {
        runStageSequence(runCrossSolver, "Cross Solver");
    } else if (event.key === 'C') {
        runStageSequence(runCrossSolver, "Cross Solver");
        runStageSequence(runCornerSolver, "Corner Solver");
    } else if (event.key === 'm') {
        runStageSequence(runCrossSolver, "Cross Solver");
        runStageSequence(runCornerSolver, "Corner Solver");
        runStageSequence(runMiddleLayerSolver, "Middle Layer Solver");
    } else if (event.key === 't') {
        runStageSequence(runCrossSolver, "Cross Solver");
        runStageSequence(runCornerSolver, "Corner Solver");
        runStageSequence(runMiddleLayerSolver, "Middle Layer Solver");
        runStageSequence(runTopCrossSolver, "Top Cross Solver");
    } else if (event.key === 'x') {
        const scramble = manualScrambleTokens.join(" ");
        solverUI.solveCurrentScramble(scramble);
    } else if (event.key === '0') {
        solverUI.resetAll();
    }
});

//Camera Controls(Orbit Controls)
const controls = new OrbitControls(camera, renderer.domElement);
controls.enableDamping = true;
controls.dampingFactor = 0.05;
controls.enablePan = false;
controls.minDistance = 4;
controls.maxDistance = 10;
controls.target.set(0, 0, 0);

//Animation Loop
function animate() {
    requestAnimationFrame(animate);
    controls.update();
    renderer.render(scene, camera);
}
animate();

//Full Screen 
fullscreenBtn.addEventListener("click", async () => {
    try{
        if(!document.fullscreenElement){
            previousWidth = container.clientWidth;
            previousHeight = container.clientHeight;
            await container.requestFullscreen();
        }
        else{
            await document.exitFullscreen();
        }
    }
    catch (error) {
        console.error("Fullscreen error:", error);
    }
});

document.addEventListener("fullscreenchange",async () => {
    const isFullScreen = document.fullscreenElement===container;
    fullscreenBtn.textContent=isFullScreen? "✕" : "⛶";
    fullscreenBtn.title = isFullScreen? "Exit fullscreen": "Enter fullscreen";
    if (isFullScreen) {
        resizeRenderer();
    } else {
        // Restore the original container dimensions
        renderer.setSize(previousWidth, previousHeight);

        camera.aspect = previousWidth / previousHeight;
        camera.updateProjectionMatrix();
    }
});

//Rsizing Window
function resizeRenderer() {
    const w = container.clientWidth;
    const h = container.clientHeight;

    if (w === 0 || h === 0) return;

    camera.aspect = w / h;
    camera.updateProjectionMatrix();

    renderer.setSize(w, h);
    renderer.setPixelRatio(
        Math.min(window.devicePixelRatio, 2)
    );
}

window.addEventListener("resize", resizeRenderer);
resizeRenderer();