import numpy as np
import struct

# --------------------------------------------------------------------
# Generate one band-limited sawtooth waveform
# --------------------------------------------------------------------
def generate_bandlimited_saw(freq, sample_rate, table_size):
    t = np.arange(table_size) / table_size
    nyquist = sample_rate / 2.0
    max_harm = int(nyquist // freq)
    if max_harm < 1:
        max_harm = 1
    wave = np.zeros(table_size)
    for h in range(1, max_harm + 1):
        wave += np.sin(2 * np.pi * h * t) / h
    wave *= -2.0 / np.pi
    wave /= np.max(np.abs(wave))  # normalize to -1..1
    return wave.astype(np.float32)

# --------------------------------------------------------------------
# Generate one band-limited triangle waveform (odd harmonics only)
# --------------------------------------------------------------------
def generate_bandlimited_triangle(freq, sample_rate, table_size):
    t = np.arange(table_size) / table_size
    nyquist = sample_rate / 2.0
    max_harm = int(nyquist // freq)
    if max_harm < 1:
        max_harm = 1
    wave = np.zeros(table_size)
    # only odd harmonics, amplitude ∝ 1/h^2, alternating phase
    for h in range(1, max_harm + 1, 2):
        wave += ((-1) ** ((h - 1) // 2)) * (1.0 / (h * h)) * np.sin(2 * np.pi * h * t)
    wave *= 8.0 / (np.pi ** 2)
    wave /= np.max(np.abs(wave))  # normalize to -1..1
    return wave.astype(np.float32)

# --------------------------------------------------------------------
# Generate full dual-waveform wavetable
# --------------------------------------------------------------------
def generate_wavetable(sample_rate=48000, table_size=512,
                       num_tables=64, output_file="sawtri64.bin"):
    """Generate a dual-waveform wavetable with binary header (num_tables, table_size)."""
    midi_notes = np.arange(0, num_tables * 2, 2)  # one table per 2 notes
    freqs = 440.0 * (2 ** ((midi_notes - 69) / 12.0))

    with open(output_file, "wb") as f:
        # Header: 2 × uint32_t → [num_tables, table_size]
        header = struct.pack("II", num_tables, table_size)
        f.write(header)

        # ---- Write 64 saw tables ----
        for freq in freqs:
            wave = generate_bandlimited_saw(freq, sample_rate, table_size)
            f.write(struct.pack(f"{table_size}f", *wave))

        # ---- Write 64 triangle tables ----
        for freq in freqs:
            wave = generate_bandlimited_triangle(freq, sample_rate, table_size)
            f.write(struct.pack(f"{table_size}f", *wave))

    print(f"Wrote {num_tables} saw + {num_tables} triangle tables "
          f"× {table_size} samples + header → {output_file}")

# --------------------------------------------------------------------
# Example call
# --------------------------------------------------------------------
if __name__ == "__main__":
    generate_wavetable()
