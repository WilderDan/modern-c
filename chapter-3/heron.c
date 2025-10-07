// C23 introduces nullptr and constexpr

#include <stdio.h>
#include <stdlib.h>

/* lower and upper iteration limits centered around 1.0 */
constexpr double eps1m01 = 1 - 0x1P-01;
constexpr double eps1p01 = 1.0 + 0x1P-01;
constexpr double eps1m24 = 1.0 - 0x1P-24;
constexpr double eps1p24 = 1.0 + 0x1P-24;

int main(int argc, char *argv[argc + 1]) {

  // process args
  for (int i = 1; i < argc; ++i) {
    double const a = strtod(argv[i], nullptr); // arg -> double
    double x = 1.0;

    for (;;) {
      printf("x: %f\teps1m01: %f\n", x, eps1m01);
      // by powers of 2
      double prod = a * x;
      if (prod < eps1m01) {
        x *= 2.0;
      } else if (eps1p01 < prod) {
        x *= 0.5;
      } else {
        break;
      }
    }
    printf("heron: a=%.5e,\tx=%.5e,\ta*x=%.12f\n", a, x, a * x);

    printf("=================================\n");

    for (;;) {
      printf("x: %f\teps1m01: %f\n", x, eps1m01);
      // Heron approximation
      double prod = a * x;
      if ((prod < eps1m24) || (eps1p24 < prod)) {
        x *= (2.0 - prod);
      } else {
        break;
      }
    }

    printf("heron: a=%.5e,\tx=%.5e,\ta*x=%.12f\n", a, x, a * x);
  }
  return EXIT_SUCCESS;
}