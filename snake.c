#include <ncurses.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

int main(void) {
  int *x = malloc(sizeof(int) * 3);
  int *y = malloc(sizeof(int) * 3);
  int n = 3, d = 'd', k, i, tx, ty, fx, fy;

  if (!x || !y)
    return (1);
  i = 0;
  while (i < n) {
    x[i] = 10 - i;
    y[i] = 5;
    i++;
  }
  srand(time(0));
  fx = rand() % 40;
  fy = rand() % 20;
  initscr();
  noecho();
  curs_set(0);
  nodelay(stdscr, TRUE);
  while (1) {
    k = getch();
    if (k == 'q')
      break;
    if ((k == 'w' && d != 's') || (k == 's' && d != 'w') ||
        (k == 'a' && d != 'd') || (k == 'd' && d != 'a'))
      d = k;
    tx = x[n - 1];
    ty = y[n - 1];
    i = n - 1;
    while (i > 0) {
      x[i] = x[i - 1];
      y[i] = y[i - 1];
      i--;
    }
    if (d == 'd')
      x[0]++;
    if (d == 'a')
      x[0]--;
    if (d == 's')
      y[0]++;
    if (d == 'w')
      y[0]--;
    if (x[0] == fx && y[0] == fy) {
      n++;
      x = realloc(x, sizeof(int) * n);
      y = realloc(y, sizeof(int) * n);
      if (!x || !y)
        break;
      x[n - 1] = tx;
      y[n - 1] = ty;
      fx = rand() % 40;
      fy = rand() % 20;
    }
    erase();
    mvaddch(fy, fx, '*');
    mvaddch(y[0], x[0], '@');
    i = 1;
    while (i < n) {
      mvaddch(y[i], x[i], 'o');
      i++;
    }
    refresh();
    usleep(100000);
  }
  endwin();
  free(x);
  free(y);
  return (0);
}
