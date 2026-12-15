FROM gcc:latest AS builder

WORKDIR /app

COPY . .

RUN g++ -O3 -std=c++17 contest_main.cpp -o breakthrough_bot

FROM debian:stable-slim

WORKDIR /app

COPY --from=builder /app/breakthrough_bot .

CMD ["./breakthrough_bot"]
