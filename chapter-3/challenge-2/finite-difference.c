#include <math.h>
#include <stdio.h>
#include <stdlib.h>

double derivative(double (*f)(double), double x) {
  double const h = 0.00000001;

  return (f(x + h) - f(x)) / h;
}

double twice(double x) { return 2 * x; }

int main(int argc, char *argv[argc + 1]) {
  // double (*func)(double);

  double x;
  puts("Input a number");
  scanf("%lf", &x);

  puts("\n[radians]");
  printf("Derivative of sin(%lf): %lf\n", x, derivative(sin, x));
  printf("Derivative of cos(%lf): %lf\n", x, derivative(cos, x));
  printf("Derivative of 2x at x = %lf: %lf\n", x, derivative(twice, x));

  return EXIT_SUCCESS;
}