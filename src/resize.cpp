#include "resize.h"
#include <csignal>
#include <signal.h>

static volatile std::sig_atomic_t g_resized = 0;
static void on_winch(int) { g_resized = 1; }

void install_resize_handler() {
  struct sigaction sa{};
  sa.sa_handler = on_winch;
  sigemptyset(&sa.sa_mask);
  sa.sa_flags = 0; // deliberately NO SA_RESTART
  sigaction(SIGWINCH, &sa, nullptr);
}

bool take_resize_flag() {
  if (g_resized) {
    g_resized = 0;
    return true;
  }
  return false;
}
