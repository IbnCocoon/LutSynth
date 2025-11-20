import numpy as np

LUT_SIZE = 2048
k = 4.0  # curvature constant (4–6 is typical)
x = np.linspace(0.0, 1.0, LUT_SIZE)
exp_lut = (1.0 - np.exp(-k * x)) / (1.0 - np.exp(-k))
exp_lut = exp_lut.astype(np.float32)

# Print formatted output for C++
print("const float CEnvelope::expLUT[%d] = {" % LUT_SIZE)
for i in range(0, LUT_SIZE, 8):
    line = ", ".join(f"{v:.8f}" for v in exp_lut[i:i+8])
    print("    " + line + ("," if i + 8 < LUT_SIZE else ""))
print("};")
