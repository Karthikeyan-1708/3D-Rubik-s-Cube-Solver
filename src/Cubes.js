import * as THREE from 'three';
import { RoundedBoxGeometry } from 'three/addons/geometries/RoundedBoxGeometry.js';
const COLOR_HEX = {
    W: 0xffffff,
    Y: 0xbaab19,
    G: 0x009b48,
    B: 0x0051ba,
    O: 0xff8000,
    R: 0xc41e3a
};

// Matches Cube::getStateString() order: U(0), D(1), F(2), B(3), L(4), R(5)
const FACE_SLOTS = [
    { face: 0, dir: [0, 1, 0],  idx: (x, y, z) => (x + 1) + (z + 1) * 3 },
    { face: 1, dir: [0, -1, 0], idx: (x, y, z) => (x + 1) + (2 - z) * 3 },
    { face: 2, dir: [0, 0, 1],  idx: (x, y, z) => (x + 1) + (1 - y) * 3 },
    { face: 3, dir: [0, 0, -1], idx: (x, y, z) => (1 - x) + (1 - y) * 3 },
    { face: 4, dir: [-1, 0, 0], idx: (x, y, z) => (z + 1) + (1 - y) * 3 },
    { face: 5, dir: [1, 0, 0],  idx: (x, y, z) => (2 - z) + (1 - y) * 3 }
];

export default class Cubes {
    constructor(scene) {
        this.scene = scene;

        this.cubies=[];
        this.cubieSize = 0.94;
        this.spacing = 1.0;
        this.stickerSize = 0.72;
        this.isTurning=false;

        // Initialize the cube
        this.createCube();
    }
    createRoundedSticker(size, radius) {
        const shape = new THREE.Shape();

        const half = size / 2;

        shape.moveTo(-half + radius, -half);
        shape.lineTo(half - radius, -half);
        shape.quadraticCurveTo(half, -half, half, -half + radius);

        shape.lineTo(half, half - radius);
        shape.quadraticCurveTo(half, half, half - radius, half);

        shape.lineTo(-half + radius, half);
        shape.quadraticCurveTo(-half, half, -half, half - radius);

        shape.lineTo(-half, -half + radius);
        shape.quadraticCurveTo(-half, -half, -half + radius, -half);

        return new THREE.ExtrudeGeometry(shape, {
            depth: 0.006,
            bevelEnabled: true,
            bevelSegments: 2,
            steps: 1,
            bevelSize: 0.004,
            bevelThickness: 0.003,
            curveSegments: 8
        });
    }
    createCubie(x,y,z){
        const cubie = new THREE.Group();

        // Create the cubie geometry
        const geometry = new RoundedBoxGeometry(this.cubieSize, this.cubieSize, this.cubieSize,4,0.075);
        const blackMaterial = new THREE.MeshStandardMaterial({ color: 0x101010,roughness: 0.32,metalness: 0.05 });
        const body = new THREE.Mesh(geometry, blackMaterial);
        //body.castShadow = true;
        //body.receiveShadow = true;
        cubie.add(body);

        // Create the stickers
        const stickerColors = {
            right: 0xff8000,  // Orange
            left:  0xc41e3a,  // Red
            up:    0xbaab19,  // Yellow
            down:  0xffffff,  // White
            front: 0x009b48,  // Green
            back:  0x0051ba   // Blue
        };

        // Each entry describes one possible sticker face
        const faces = [
            {
                direction: new THREE.Vector3(1, 0, 0),
                color: stickerColors.right,
                visible: x === 1
            },
            {
                direction: new THREE.Vector3(-1, 0, 0),
                color: stickerColors.left,
                visible: x === -1
            },
            {
                direction: new THREE.Vector3(0, 1, 0),
                color: stickerColors.up,
                visible: y === 1
            },
            {
                direction: new THREE.Vector3(0, -1, 0),
                color: stickerColors.down,
                visible: y === -1
            },
            {
                direction: new THREE.Vector3(0, 0, 1),
                color: stickerColors.front,
                visible: z === 1
            },
            {
                direction: new THREE.Vector3(0, 0, -1),
                color: stickerColors.back,
                visible: z === -1
            }
        ];

        for(const face of faces){
            if(!face.visible){
                continue;
            }
            const isCentre=Math.abs(x)+Math.abs(y)+Math.abs(z)===1;
            const cornerRadius=isCentre?0.3:0.074;
            const updatedStickerSize=isCentre?0.77:this.stickerSize;
            /*const cornerRadius=0.075;
            const updatedStickerSize=this.stickerSize;*/
            const stickerGeometry=this.createRoundedSticker(updatedStickerSize,cornerRadius);
            const stickerMaterial=new THREE.MeshStandardMaterial({color:face.color,roughness: 0.4,metalness: 0.0,side: THREE.DoubleSide});
            const sticker=new THREE.Mesh(stickerGeometry,stickerMaterial);

            //Shifting slightly outside the black body
            sticker.position.copy(face.direction).multiplyScalar(this.cubieSize / 2 + 0.003);

            const normal = new THREE.Vector3(0, 0, 1);

            sticker.quaternion.setFromUnitVectors(normal,face.direction);

            sticker.castShadow = false;
            sticker.receiveShadow = true;

            cubie.add(sticker);
        }
        cubie.position.set(x*this.spacing,y*this.spacing,z*this.spacing);

        cubie.userData.gridPosition = { x, y, z };

        this.cubies.push(cubie);

        this.scene.add(cubie);
    }

    createCube(){
        for(let x=-1;x<=1;x++){
            for(let y=-1;y<=1;y++){
                for(let z=-1;z<=1;z++){
                    if(x ===0 && y ===0 && z===0){
                        continue;
                    }
                    this.createCubie(x,y,z);
                }
            }
        }
        console.log("Rubik's Cube created!");
        console.log("Total cubies:", this.cubies.length);
    }
    getCubies(){
        return this.cubies;
    }
    rotateFace(axis, layer, angle,duration=250) {
        if(this.isTurning){
            return Promise.resolve();
        }
        this.isTurning=true;
        return new Promise((resolve)=>{
        const pivot=new THREE.Group();
        this.scene.add(pivot);
        const selectedCubies=this.cubies.filter(cubie => Math.round(cubie.position[axis]) === layer);
        selectedCubies.forEach(cubie => {
            pivot.attach(cubie);
        });
        const start=performance.now();
        const animate=(time)=>{
            const progress=Math.min((time-start)/duration,1);
            //3t^2-2t^3(Smooth Interpolation)
            //const smooth=progress*progress*(3-2*progress);
            //pivot.rotation[axis]=angle*smooth;
            //Spring-like overshoot
            const c1 = 2.2;
            const eased = 1 + (c1 + 1) * Math.pow(progress - 1, 3)+ c1 * Math.pow(progress - 1, 2);
            pivot.rotation[axis]=angle*eased;
            if(progress<1){
                requestAnimationFrame(animate);
            }
            else{
                pivot.rotation[axis]=angle;
                pivot.updateMatrixWorld(true);
                selectedCubies.forEach(cubie=>{
                    this.scene.attach(cubie);
                    //Rouding Off positions
                    cubie.position.set(Math.round(cubie.position.x),Math.round(cubie.position.y),Math.round(cubie.position.z));
                });
                this.scene.remove(pivot);
                this.isTurning=false;
                resolve();
            }
        };
        requestAnimationFrame(animate);
    });
    }
    resetCube() {
        this.cubies.forEach(cubie => {this.scene.remove(cubie);});
        this.cubies = [];
        this.isTurning = false;
        this.createCube();
    }
    setStateColors(state) {
    if (!state || state.length !== 54) return;
    this.resetCube();

    const normal = new THREE.Vector3();
    for (const cubie of this.cubies) {
        const { x, y, z } = cubie.userData.gridPosition;
        for (const child of cubie.children) {
            if (child.geometry?.type !== "ExtrudeGeometry") continue;

            normal.set(0, 0, 1).applyQuaternion(child.quaternion);
            const dx = Math.round(normal.x);
            const dy = Math.round(normal.y);
            const dz = Math.round(normal.z);

            const slot = FACE_SLOTS.find(
                (s) => s.dir[0] === dx && s.dir[1] === dy && s.dir[2] === dz
            );
            if (!slot) continue;

            const ch = state[slot.face * 9 + slot.idx(x, y, z)];
            if (COLOR_HEX[ch] !== undefined) {
                child.material.color.setHex(COLOR_HEX[ch]);
            }
        }
    }
    }
}