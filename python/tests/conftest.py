import signal

import pytest

TIMEOUT_SECONDS = 2


@pytest.fixture(autouse=True)
def fail_on_infinite_loop():
    """Fail a test that runs too long instead of hanging the whole run.

    Several implementations loop forever on some inputs; this turns that into
    a normal test failure. Uses SIGALRM, so it only works on Linux and macOS.
    """
    if not hasattr(signal, "SIGALRM"):
        yield
        return

    def on_timeout(signum, frame):
        raise TimeoutError(f"test took longer than {TIMEOUT_SECONDS}s (infinite loop?)")

    previous = signal.signal(signal.SIGALRM, on_timeout)
    signal.alarm(TIMEOUT_SECONDS)
    try:
        yield
    finally:
        signal.alarm(0)
        signal.signal(signal.SIGALRM, previous)
