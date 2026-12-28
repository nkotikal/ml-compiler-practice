// Smoke test for MLGO register-allocation priority training logs.
// Build at -O3 with development advisor + -regalloc-priority-training-log=...

__attribute__((noinline))
static int kernel(int n) {
  int a = 1, b = 2, c = 3, d = 4, e = 5, f = 6, g = 7, h = 8;
  int i = 0, j = 9, k = 10, m = 11;
  for (; i < n; ++i) {
    a = (a + b) ^ i;
    b = (b + c) ^ (i * 3);
    c = (c + d) ^ (i * 5);
    d = (d + e) ^ (i * 7);
    e = (e + f) + (a & 15);
    f = (f + g) + (b & 15);
    g = (g + h) + (c & 15);
    h = (h + a) + (d & 15);
    j = (j + k) + (e & 31);
    k = (k + m) + (f & 31);
    m = (m + j) + (g & 31);
  }
  return a + b + c + d + e + f + g + h + j + k + m;
}

int main(void) {
  volatile int n = 8000;
  return kernel(n) & 255;
}