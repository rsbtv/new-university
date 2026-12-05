FROM node:20-bullseye

RUN apt-get update && apt-get install -y python3 && rm -rf /var/lib/apt/lists/*

WORKDIR /app

COPY . .

WORKDIR /app/backend
RUN npm install

WORKDIR /app

RUN chmod +x start.sh

EXPOSE 2026

CMD ["./start.sh"]