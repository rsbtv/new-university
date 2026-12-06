FROM python:3.11-slim

WORKDIR /app

# Copy requirements and install dependencies
COPY requirements.txt .
RUN pip install --no-cache-dir -r requirements.txt

# Copy application files
COPY . .

# Initialize database
RUN python database.py

ENV FLASK_APP=app.py
ENV FLASK_RUN_PORT=59672

EXPOSE 59672

# Run application
CMD ["sh", "-c", "python database.py && flask run --host=0.0.0.0 --port=${ENTRY_PORT:-59672}"]
