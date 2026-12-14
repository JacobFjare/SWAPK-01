FROM ubuntu:26.10

RUN apt-get update \
    && apt-get install -y --no-install-recommends \
        g++ libboost-dev libncurses-dev ncurses-base \
    && rm -rf /var/lib/apt/lists/*

WORKDIR /project/src
COPY src/ ./

ENV TERM=xterm-256color
CMD ["bash"]