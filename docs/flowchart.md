# Firmware and Rendering Flow

## Initialization sequence

```mermaid
flowchart TD
    A([Reset]) --> B[Start USB serial]
    B --> C[Assign SPI0 SCK, TX and RX pins]
    C --> D[SPI.begin]
    D --> E[Construct and begin ILI9341]
    E --> F[Set rotation]
    F --> G[Draw startup screen]
    G --> H[Enter main loop]
```

## SPI transfer flow

```mermaid
flowchart TD
    A[Application calls GFX primitive] --> B[GFX generates pixel operations]
    B --> C[ILI9341 driver configures address window]
    C --> D[Assert CS]
    D --> E[DC LOW: command]
    E --> F[DC HIGH: parameters and pixel data]
    F --> G[Clock bits using SCK, MOSI]
    G --> H[Release CS]
    H --> I[Display controller updates GRAM]
```

## Menu flow

```mermaid
stateDiagram-v2
    [*] --> Information
    Information --> Graphics: 1
    Information --> Text: 2
    Information --> Colors: 3
    Information --> DisplayTest: 5
    Graphics --> Text: n
    Text --> Colors: n
    Colors --> Information: n
    Information --> DisplayTest: n
    DisplayTest --> Graphics: n
```

## Rendering strategy

The menu parser updates the current page state. The main loop compares it with the last rendered state. Only a state change triggers a renderer, which clears and redraws that page once. The loop then returns to polling serial input.
