FROM alpine:3.20 AS builder
RUN apk add --no-cache g++
COPY calc.cpp .
RUN g++ -std=c++17 -O2 -o /calc calc.cpp

FROM alpine:3.20
RUN apk add --no-cache libstdc++ readline
COPY --from=builder /calc /usr/local/bin/calc
COPY entrypoint.sh /entrypoint.sh
RUN chmod +x /entrypoint.sh
ENTRYPOINT ["/entrypoint.sh"]
