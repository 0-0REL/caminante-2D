import socket

ESP_IP = "192.168.4.1"
ESP_PORT = 5000
OUTPUT_FILE = "dado_resultados.txt"


def guardar_en_archivo(valores: list[str], filename: str = OUTPUT_FILE) -> None:
    with open(filename, "a", encoding="utf-8") as f:
        # f.write(f"=== Sesión finalizada: {timestamp} (total: {len(valores)}) ===\n")
        for idx, val in enumerate(valores, start=1):
            f.write(f"{val}\n")
        f.write("\n")
    print(f"Guardados {len(valores)} valores en '{filename}'.")


def escuchar_esp() -> None:
    valores: list[str] = []
    print(f"Conectando a {ESP_IP}:{ESP_PORT}...")

    with socket.create_connection((ESP_IP, ESP_PORT), timeout=None) as sock:
        print("Conectado. Esperando datos del ESP-01S...")
        buffer = ""

        while True:
            chunk = sock.recv(1024)
            if not chunk:
                print("Conexión cerrada por el ESP-01S.")
                if valores:
                    guardar_en_archivo(valores)
                break

            buffer += chunk.decode("utf-8", errors="ignore")
            while "\n" in buffer:
                linea, buffer = buffer.split("\n", 1)
                mensaje = linea.strip()
                if not mensaje:
                    continue

                if mensaje == "P":
                    print("Señal de paro ('P') recibida.")
                    guardar_en_archivo(valores)
                    valores.clear()  # Listo para una nueva sesion sin salir
                else:
                    valores.append(mensaje)
                    print(f"Recibido: {mensaje}")


if __name__ == "__main__":
    try:
        escuchar_esp()
    except KeyboardInterrupt:
        print("\nScript detenido manualmente.")
