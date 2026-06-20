#include <WiFi.h>
#include <WebServer.h>

const char* ssid = "Samsung ACM";
const char* password = "susanadistancia";

WebServer server(80);

const int potenciometro = 34;
const int leds = 18;
int valor = 0;
bool estado = false;
int umbral = 1500;

String paginaHTML() {
  String html = "<!DOCTYPE html><html><head><meta charset='UTF-8'>";
  html += "<title>Potenciometro</title>";
  html += "<style>body { font-family: Arial; text-align:center; margin-top:50px; font-size: 25px; }</style>";
  html += "</head><body>";
  html += "<h1>Potenciometro con alarma</h1>";
  html += "<div style='display:inline-block; border:3px solid #333; padding:30px; border-radius:25px;'>";
  html += "Estado: <span id='estado'>NORMAL</span><br>";
  html += "Valor: <span id='valor'>0</span>";
  html += "</div>";

  html += "<div>Umbral actual: " + String(umbral) + "<br>";
  html += "<input type='number' id='nuevoUmbral' placeholder='Nuevo umbral'>";
  html += "<button onclick='cambiarUmbral()'>Guardar</button></div>";

  html += "<script>";
  html += "function cambiarUmbral() {";
  html += "  let u = document.getElementById('nuevoUmbral').value;";
  html += "  fetch('/setUmbral?u=' + u);";
  html += "}";

  html += "function actualizar(){";
  html += "  fetch('/valor').then(r => r.json()).then(data => {";
  html += "    document.getElementById('valor').innerHTML = data.val;";
  html += "    document.getElementById('estado').innerHTML = (data.est == 1) ? 'ALERTA' : 'NORMAL';";
  html += "  });";
  html += "}";
  html += "setInterval(actualizar, 200);";
  html += "</script>";
  html += "</body></html>";
  return html;
}

void handleRoot() {
  server.send(200, "text/html", paginaHTML());
}

void handleEstado() {
  String json = "{\"val\":" + String(valor) + ", \"est\":" + (estado ? "1" : "0") + "}";
  server.send(200, "application/json", json);
}

void setup() {
  Serial.begin(115200);
  pinMode(leds, OUTPUT);

    WiFi.begin(ssid, password);
  Serial.print("Conectando");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  
  Serial.println("\nConectado!");
  Serial.print("IP: ");
  Serial.println(WiFi.localIP());

  server.on("/", handleRoot);
  server.on("/valor", handleEstado);

  server.on("/setUmbral", []() {
    if (server.hasArg("u")) {
      umbral = server.arg("u").toInt();
    }
    server.send(200, "text/plain", "OK");
  });

  server.begin();
}

void loop() {
  valor = analogRead(potenciometro);

  estado = (valor > umbral);

 if (estado) {
    digitalWrite(leds, HIGH);
    delay(100);
    digitalWrite(leds, LOW);
    delay(100);
  }
  else {
    digitalWrite(leds, HIGH);
  }

  server.handleClient();
}