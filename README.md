# Richard & Thanos

A gesture-controlled Arduino robot pair (**Thanos** as the wearable IMU/Bluetooth transmitter and **Richard** as the receiver/actuator) powered by a custom C++ backpropagation neural network.

![Neural Network Architecture](Docs/nn.png)

## Repository Structure

- `CppSources/` — C++ tools for training and deploying the feedforward neural network:
  - `BackProp.cpp` — Backpropagation training on recorded IMU time-series data (`INPUT_N=12`, `HIDDEN_N=18`, `LEARNING_RATE=0.5`)
  - `CheckPattern.cpp` — Inference/evaluation tool against recorded gesture datasets
  - `SetWeights.cpp` — Exports trained `Weights/weights0.dat` and `Weights/weights1.dat` directly into `ToRunOnRichard/ToRunOnRichard.ino`
  - `AddZeros.cpp` — Dataset preprocessing utility
- `ToRunOnThanos/ToRunOnThanos.ino` — Arduino sketch for the MPU6050 gyroscope/accelerometer transmitter over Bluetooth (`SoftwareSerial`)
- `ToRunOnRichard/ToRunOnRichard.ino` — Arduino sketch for the receiver running the trained neural network
- `SearchInterface/SearchInterface.ino` — I2C scanner utility for verifying MPU6050 wiring
- `Data/` — Recorded gesture datasets (`*.dat`)
- `Weights/` — Trained network weights (`weights0.dat`, `weights1.dat`)
- `Docs/` — Project documentation ([`docs.pdf`](Docs/docs.pdf), [`presentazione.pdf`](Docs/presentazione.pdf))

## Build & Train

Compile all C++ utilities:

```bash
./CompileAll.sh
```

Train on all `.dat` files in `Data/`:

```bash
./Train.sh
```

Update the Arduino sketch weights from `Weights/`:

```bash
./SetWeights
```
