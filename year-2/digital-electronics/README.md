# Digital Electronics — Course Assignment

## Part 1: RC Circuits (`rc-circuits/`)

Studying the transient response of a series RC circuit (input applied across the resistor $R$, output measured across the capacitor $C$ connected to $+V_{cc}$), driven by a periodic square wave with period $2T = 100\text{ ms}$ ($T = 50\text{ ms}$ logic HIGH, $T = 50\text{ ms}$ logic LOW).

### Analyzed Cases

To contrast circuit dynamics based on the time constant $\tau = R \cdot C$, two component configurations were analyzed:

1. **Case 1 ($3\tau < T$): Fast Charge / Discharge**
   - **Components:** $C = 1\,\mu\text{F}$, $R = 10\text{ k}\Omega$
   - **Time constant:** $\tau = 10\text{ ms} \implies 3\tau = 30\text{ ms} < 50\text{ ms}$
   - **Behavior:** The capacitor charges and discharges almost completely within each half-period, reaching steady state before the next transition.

2. **Case 2 ($3\tau > T$): Slow Charge / Discharge**
   - **Components:** $C = 1\,\mu\text{F}$, $R = 25\text{ k}\Omega$
   - **Time constant:** $\tau = 25\text{ ms} \implies 3\tau = 75\text{ ms} > 50\text{ ms}$
   - **Behavior:** Transitions remain incomplete; the output signal does not reach the full rail limits ($0\text{ V}$ or $5\text{ V}$), demonstrating low-pass attenuation behavior.

### Simulation & Results

The transient response was modeled in MATLAB (`rc-circuits/simulare_rc.mlx`) using the transfer function $H(s) = \frac{1}{\tau s + 1}$ and `lsim`.

![RC Circuit Simulation Plots](rc-circuits/grafice.png)

---

## Part 2: Logic Gates Comparative Study (`logic-gates/porti_logice.pdf`)

Comparative datasheet analysis of two dual/quad 2-input NOR IC families based on Texas Instruments specifications:

- **74LS02** (Low-power Schottky TTL) vs. **74HC02** (High-Speed CMOS)
- **Evaluated parameters:** input/output voltage thresholds ($V_{OH}, V_{OL}, V_{IH}, V_{IL}$), supply voltage ($V_{CC}$) and supply current ($I_{CC}$), and signal propagation delays ($t_{pd}$).
- **Fan-out calculation:** theoretical maximum output loading capacity computed from TTL input/output current limits ($I_{IL}, I_{IH}, I_{OL}, I_{OH}$).
