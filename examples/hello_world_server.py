from turbomq import TurboEngine


def process(engine):
    q = engine.get_queue("world")
    while True:
        message = q.pop("hello", 60)
        if message is not None:
            name = message.content
            print(f"{name} said hello :)")
            q.push(name, f"hello {name}")
            print(f"Greetings backed to: {name}")
        else:
            print("Nobody said hello :(")


try:
    e = TurboEngine("tcp://127.0.0.1:33444")
    e.run()
    process(e)
except KeyboardInterrupt:
    print("\nBye :)")
