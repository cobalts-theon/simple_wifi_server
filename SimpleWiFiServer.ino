/*
 WiFi Web Server LED Blink

 A simple web server that lets you blink an LED via the web.
 This sketch will print the IP address of your WiFi Shield (once connected)
 to the Serial monitor. From there, you can open that address in a web browser
 to turn on and off the LED on pin 5.

 If the IP address of your shield is yourAddress:
 http://yourAddress/H turns the LED on
 http://yourAddress/L turns it off

 This example is written for a network using WPA2 encryption. For insecure
 WEP or WPA, change the Wifi.begin() call and use Wifi.setMinSecurity() accordingly.

 Circuit:
 * WiFi shield attached
 * LED attached to pin 5

 created for arduino 25 Nov 2012
 by Tom Igoe

ported for sparkfun esp32
31.01.2017 by Jan Hendrik Berlin

 */

#include <WiFi.h>
#include <DHT.h>

#define dhtpin 4
#define dhttype DHT11

const char *ssid = "Tai_Guest";
const char *password = "159aguest";

DHT dht(dhtpin, dhttype);
NetworkServer server(80);

void setup() {
  Serial.begin(115200);
  dht.begin();

  delay(10);

  // We start by connecting to a WiFi network

  Serial.println();
  Serial.println();
  Serial.print("Connecting to ");
  Serial.println(ssid);

  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("");
  Serial.println("WiFi connected.");
  Serial.println("IP address: ");
  Serial.println(WiFi.localIP());

  server.begin();
}

void loop() {
WiFiClient client = server.available();

  if (client) {
    String request = client.readStringUntil('\r'); 
    client.flush();

    // Kiểm tra nếu request là yêu cầu lấy dữ liệu JSON (/data)
    if (request.indexOf("/data") != -1) {
      float h = dht.readHumidity();
      float t = dht.readTemperature();

      client.println("HTTP/1.1 200 OK");
      client.println("Content-Type: application/json");
      client.println("Connection: close");
      client.println();
      // Trả về định dạng JSON
      client.print("{\"temp\":\""); client.print(t); 
      client.print("\",\"humi\":\""); client.print(h); client.println("\"}");
    } 
    // Nếu không, trả về toàn bộ trang giao diện HTML
    else {
      client.println("HTTP/1.1 200 OK");
      client.println("Content-Type: text/html");
      client.println("Connection: close");
      client.println();
      client.println("<!DOCTYPE HTML><html><head>");
      client.println("<meta charset='UTF-8'>");
      // client.println("<style>body{font-family:Arial; text-align:center; padding-top:50px;} h1{color:#007bff;}</style>");
      
      client.println("<script>");
      client.println("setInterval(function() {");
      client.println("  fetch('/data').then(response => response.json()).then(data => {");
      client.println("    document.getElementById('temp').innerText = data.temp;");
      client.println("    document.getElementById('humi').innerText = data.humi;");
      client.println("  });");
      client.println("}, 1000);");
      client.println("</script>");

      client.println("</head><body>");
      client.println("<h1>ESP32 DHT Server</h1>");
      client.println("<p>Nhiệt độ: <span id='temp'>0</span> *C</p>");
      client.println("<p>Độ ẩm: <span id='humi'>0</span> %</p>");
      client.println("</body></html>");
    }
    
    delay(1);
    client.stop();
  }
}