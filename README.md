# TurboMQ

**TurboMQ** is an experimental message queue system for Python. It is written in C
and Cython to avoid Python GIL bottlenecks and to use multiple CPU cores.

In internal tests, TurboMQ can produce and consume millions of messages per
second. The project is still in alpha, so APIs, behavior, and protocols may
change.

## Why TurboMQ?

Many message queue systems, including **RabbitMQ** and **ZeroMQ**, are designed
primarily for backend processing, such as distributing jobs between workers or
finishing asynchronous business transactions. TurboMQ can also distribute work,
but it was designed around large numbers of producers, consumers, queues, and
topics.

**Redis** has an excellent network I/O model, but a single Redis instance uses
one CPU core for command execution. TurboMQ is designed to use multiple cores in
one process without requiring a local cluster.

**ZeroMQ** is fast, stable, and useful for many workloads. For topic-based
PUB/SUB messaging, subscribers must already be connected before messages are
published, otherwise messages can be lost.

## Technical notes

TurboMQ is a Python extension module implemented with C and Cython. It uses its
own multi-threaded event loop so it can use available CPU cores efficiently.

Current platform notes:

- Linux is the primary supported platform.
- Windows is not supported yet.
- BSD systems currently use POSIX `poll`; `kqueue` support is not implemented
  yet.

## Installation

Install the package from PyPI:

```bash
pip install turbomq
```

Or with `uv`:

```bash
uv pip install turbomq
```

To install from source:

```bash
git clone https://github.com/turbomq/engine.git
cd engine
uv sync
uv pip install .
```

For development, build the Cython extension in place:

```bash
uv run python setup.py build_ext --inplace
```

## Usage

Start a TurboMQ engine:

```python
import time

from turbomq import TurboEngine

engine = TurboEngine("tcp://127.0.0.1:33444")
engine.run()

# run() does not block the main thread.
time.sleep(10 * 60)

engine.stop()
engine.destroy()
```

Send and receive a message from a client:

```python
from turbomq import TurboClient

client = TurboClient("tcp://127.0.0.1:33444")
queue = client.get_queue("test")

queue.push("hello", "turbo")

message = queue.pop("hello", 2)
if message is not None:
    print(message.content.decode("utf-8"))

client.close()
```

The `pop()` timeout is in seconds. It returns `None` when the timeout expires.

### Server and client example

**Server code:**

```python
import time

from turbomq import TurboEngine

engine = TurboEngine("tcp://127.0.0.1:33444")
engine.run()

queue = engine.get_queue("test")

while True:
    message = queue.pop("hello", 1)
    if message is not None:
        print("Client says: " + message.content.decode("utf-8"))
        queue.push("response", "Hi Client.")
        break

time.sleep(2)

engine.stop()
engine.destroy()
```

**Client code:**

```python
from turbomq import TurboClient

client = TurboClient("tcp://127.0.0.1:33444")
queue = client.get_queue("test")

queue.push("hello", "Hi Server.")

message = queue.pop("response", 1)
if message is not None:
    print("Server says: " + message.content.decode("utf-8"))

client.close()
```

## Development

Run the local build checks:

```bash
uv lock
uv sync --locked --dev
uv run python setup.py build_ext --inplace
uv run python -m build
uv run twine check dist/*
```

## Roadmap

- Stabilize the protocol and engine behavior.
- Add client libraries for other programming languages.
- Extend queue features and operational tooling.
