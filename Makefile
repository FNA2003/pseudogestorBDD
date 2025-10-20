# Compilador
CC = gcc
CFLAGS = -Wall -Wextra -Ilib

# Carpeta donde se compilará todo
BUILD_DIR = build


# Archivos necesarios en cada build
CLIENT_SRC = src/client.c lib/common.c lib/clientFunctions.c
SERVER_SRC = src/server.c lib/common.c lib/serverFunctions.c lib/loks.c

# Dirección de cada ejecutables
CLIENT_BIN = $(BUILD_DIR)/client.out
SERVER_BIN = $(BUILD_DIR)/server.out


# Crear la carpeta build si no existe
$(BUILD_DIR):
	@mkdir -p $(BUILD_DIR)


# Por defecto, se compilará todo
all: build-client build-server


# Compilación del cliente
build-client: $(BUILD_DIR)
	@echo "Compilando cliente..."
	$(CC) $(CFLAGS) -o $(CLIENT_BIN) $(CLIENT_SRC)
	@echo "Cliente compilado: $(CLIENT_BIN)"

# Compilación del servidor
build-server: $(BUILD_DIR)
	@echo "Compilando servidor..."
	$(CC) $(CFLAGS) -o $(SERVER_BIN) $(SERVER_SRC)
	@echo "Servidor compilado: $(SERVER_BIN)"