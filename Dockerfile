
FROM gcc:14

WORKDIR /app

COPY main.c traffic.h signals.h ./

RUN gcc -Wall -Wextra -std=c11 main.c -o traffic

CMD ["./traffic", "fixed", "normal", "42"]
