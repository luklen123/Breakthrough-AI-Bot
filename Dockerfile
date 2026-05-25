FROM gcc:latest AS builder

WORKDIR /app

COPY . .

RUN g++ -03 constest_main.cpp -o breakthrough_bot

FROM debian:stable-slim

WORKDIR /app

COPY --from=builder /app/breakthrough_bot .

CMD ["./breakthrough_bot"]
