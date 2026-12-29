# Run instructions

## Use the Dockerfile

From the repository root, build:

```bash
docker build -t snake .
```

Then start the container::

```bash
docker run --rm -it snake
```

To save the memory (de)allocation logs locally, start the container from the project root with:

```bash
docker run --rm -it -v "$(pwd)/src/logs:/project/src/logs" snake
```
After running the game inside the container, the log is available at `src/logs/logFile.txt`.

This opens a Bash shell in the project's `src` directory.

## Play the game and try different settings

Inside the container, start by running:

```bash
./build.sh
```

Enter a value at each prompt. For example:

| Prompt | Value |
|---|---|
| Player Count | `1` |
| Speed | `4` |
| Width | `20` |
| Height | `20` |
| Player 1 name | `Player` |

Run:

```bash
./program

```

And the game will start. Use WASD to steer. Try to get as many fruits as possbile without hitting the walls or yourself.

After the game ends, run `./program` again to replay, or rerun `./build.sh` to generate a new configuration and rebuild.

You could for instance rebuild with 4 players.