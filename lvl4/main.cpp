#include "board.h"

int main() {
  Heartbeat hb(0);
  Heartbeat green(16);
  Heartbeat yellow(17);
  Heartbeat red(18);

  while (true) {
    hb.tick();
    green.tick();
    yellow.tick();
    red.tick();
  }
}
