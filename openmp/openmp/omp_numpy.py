import numpy as np
import time
import os
# Generate random 1000x1000 matrices
A = np.random.rand(1000, 1000)
B = np.random.rand(1000, 1000)
# Measure time of matrix multiplication
start = time.perf_counter()
C = np.matmul(A, B)
end = time.perf_counter()
print(C.shape)
print(f"Time taken for 1000x1000 matrix multiplication: {(end - start)*1000:.6f} ms")
