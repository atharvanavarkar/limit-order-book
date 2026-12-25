FROM gcc:14
RUN apt-get update && apt-get install -y libsqlite3-dev
WORKDIR /app
COPY include include
COPY src src
COPY third_party third_party
RUN g++ -O2 -std=c++17 -Iinclude src/server.cpp src/OrderBook.cpp -o server -lsqlite3 -pthread
CMD ["./server"]
