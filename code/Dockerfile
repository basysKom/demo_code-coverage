FROM debian:trixie-slim

RUN apt-get update && \
	apt-get install -y --no-install-recommends --no-install-suggests \
		ninja-build cmake g++ gcovr libgtest-dev && \
	rm -rf /var/lib/apt/lists/*

WORKDIR /src
