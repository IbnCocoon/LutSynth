import numpy as np

LUT_SIZE = 512
k = 3.0   # exponential factor (tweakable!)

# x goes from 0 to 1
x = np.linspace(0.0, 1.0, LUT_SIZE)

# exponential scaling curve
y = x ** k

# normalize fully (not strictly necessary but consistent)
y /= np.max(y)

# Print in C-array format
print("static const float ExpLUT[{}] = {{".format(LUT_SIZE))
for i in range(LUT_SIZE):
    print(f"    {y[i]:.8f},")
print("};")
