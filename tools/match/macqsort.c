// The game was built on a Mac. Clang sorts some lists with the C library's qsort, and lists with equal elements come out in another
// order there than on Linux, which changes registers and the order of some stores in big functions. This is the algorithm of the
// Mac's qsort (Bentley and McIlroy, "Engineering a Sort Function", with FreeBSD's changes), to preload into the Linux clang:
//   cc -O2 -shared -fPIC -o libmacqsort.so macqsort.c
#include <stddef.h>
#include <string.h>

typedef int (*Compare)(const void *, const void *);

static void Swap(char *a, char *b, size_t n) {
  while (n--) {
    char t = *a;
    *a++ = *b;
    *b++ = t;
  }
}
static char *Median(char *a, char *b, char *c, Compare cmp) {
  return cmp(a, b) < 0 ? (cmp(b, c) < 0 ? b : (cmp(a, c) < 0 ? c : a)) : (cmp(b, c) > 0 ? b : (cmp(a, c) < 0 ? a : c));
}
static size_t Min(size_t a, size_t b) { return a < b ? a : b; }

void qsort(void *base, size_t n, size_t size, Compare cmp) {
  char *a = base, *pa, *pb, *pc, *pd, *pl, *pm, *pn;
  size_t d, r;
  int c, swapped;
again:
  swapped = 0;
  if (n < 7) {
    for (pm = a + size; pm < a + n * size; pm += size)
      for (pl = pm; pl > a && cmp(pl - size, pl) > 0; pl -= size) Swap(pl, pl - size, size);
    return;
  }
  // The Mac's changes to heapsort when the halves are very uneven. That is left out here.
  pm = a + n / 2 * size;
  if (n > 7) {
    pl = a;
    pn = a + (n - 1) * size;
    if (n > 40) {
      d = n / 8 * size;
      pl = Median(pl, pl + d, pl + 2 * d, cmp);
      pm = Median(pm - d, pm, pm + d, cmp);
      pn = Median(pn - 2 * d, pn - d, pn, cmp);
    }
    pm = Median(pl, pm, pn, cmp);
  }
  Swap(a, pm, size);
  pa = pb = a + size;
  pc = pd = a + (n - 1) * size;
  for (;;) {
    while (pb <= pc && (c = cmp(pb, a)) <= 0) {
      if (c == 0) {
        swapped = 1;
        Swap(pa, pb, size);
        pa += size;
      }
      pb += size;
    }
    while (pb <= pc && (c = cmp(pc, a)) >= 0) {
      if (c == 0) {
        swapped = 1;
        Swap(pc, pd, size);
        pd -= size;
      }
      pc -= size;
    }
    if (pb > pc) break;
    Swap(pb, pc, size);
    swapped = 1;
    pb += size;
    pc -= size;
  }
  pn = a + n * size;
  r = Min(pa - a, pb - pa);
  Swap(a, pb - r, r);
  r = Min(pd - pc, pn - pd - size);
  Swap(pb, pn - r, r);
  if (!swapped) {
    r = 1 + n / 4;
    for (pm = a + size; pm < a + n * size; pm += size)
      for (pl = pm; pl > a && cmp(pl - size, pl) > 0; pl -= size) {
        Swap(pl, pl - size, size);
        if ((size_t)++swapped > r) goto halves;
      }
    return;
  }
halves:
  if ((r = pb - pa) > size) qsort(a, r / size, size, cmp);
  if ((r = pd - pc) > size) {
    a = pn - r;
    n = r / size;
    goto again;
  }
}
