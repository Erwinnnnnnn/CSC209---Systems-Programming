FROM ubuntu:22.04

RUN apt-get update && apt-get install -y \
    gcc \
    make \
    python3 \
    python3-pip \
    && rm -rf /var/lib/apt/lists/*

RUN pip3 install flask flask-cors

WORKDIR /app

COPY a3/ ./a3/

WORKDIR /app/a3

RUN make

COPY server.py /app/server.py

WORKDIR /app

EXPOSE 8080

CMD ["python3", "server.py"]
