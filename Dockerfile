FROM gcc:14 AS builder
WORKDIR /src
COPY . .
RUN make clean && make -j$(nproc) release

FROM debian:trixie-slim
WORKDIR /app
COPY --from=builder /src/HormarGame .
CMD ["./HormarGame"]