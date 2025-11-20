import numpy as np

def generate_log2_lut(size=256, output_file="log2lut.txt"):
    """Generate a 256-point log2 lookup table for use in Circle/C++."""
    x = np.linspace(1.0, 2.0, size)
    lut = np.log2(x)
    with open(output_file, "w") as f:
        f.write("static const float log2LUT[%d] = {\n" % size)
        for i, val in enumerate(lut):
            f.write(f"    {val:.8f}f")
            if i < size - 1:
                f.write(",")
            if (i + 1) % 8 == 0:
                f.write("\n")
        f.write("};\n")
    print(f"Generated {size}-point log2 LUT → {output_file}")

if __name__ == "__main__":
    generate_log2_lut()
