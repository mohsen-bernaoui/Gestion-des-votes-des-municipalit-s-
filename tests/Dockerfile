FROM debian:bookworm-slim
RUN apt-get update && apt-get install -y --no-install-recommends gcc make pkg-config libc6-dev libgtk2.0-dev \
    xvfb xdotool imagemagick x11-utils openbox fonts-dejavu-core && rm -rf /var/lib/apt/lists/*
