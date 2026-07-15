// ==========================================
// Centralni uređaj — Korak 3: Ethernet + Watchdog + MAC identitet
// MAC se čita POSLE uspešne Ethernet konekcije (testiramo redosled)
// ==========================================
#include <WiFi.h>
#include <EthernetESP32.h>
#include <esp_task_wdt.h>

#define WDT_TIMEOUT 15

#define PIN_CS  5
#define PIN_RST 4

ENC28J60Driver driver(PIN_CS, -1, PIN_RST);

String mojaMAC = "";
String mojaIP  = "";

void setup() {
  Serial.begin(115200);
  delay(1000);
  Serial.println("\n🚀 Centralni uređaj se pokreće...");

  // Watchdog
  esp_task_wdt_config_t twdt_config = {
      .timeout_ms = WDT_TIMEOUT * 1000,
      .idle_core_mask = (1 << portNUM_PROCESSORS) - 1,
      .trigger_panic = true
  };
  esp_err_t wdtErr = esp_task_wdt_init(&twdt_config);
  if (wdtErr == ESP_ERR_INVALID_STATE) {
    esp_task_wdt_reconfigure(&twdt_config);
    Serial.println("ℹ️ WDT rekonfigurisan na " + String(WDT_TIMEOUT) + "s.");
  }
  esp_task_wdt_add(NULL);

  Ethernet.init(driver);

  Serial.println("Pokrecem DHCP...");
  esp_task_wdt_reset();

  if (Ethernet.begin() == 0) {
    Serial.println("❌ DHCP NEUSPESAN. Proveri kabl/napajanje/kontakte.");
    return;
  }

  mojaIP = Ethernet.localIP().toString();
  Serial.print("✅ IP adresa: ");
  Serial.println(mojaIP);

  // WiFi mode postavljamo TEK SADA, posle uspešne Ethernet konekcije,
  // samo da bismo dobili fabrički MAC identitet (radio ostaje neiskorišćen za saobraćaj)
  WiFi.mode(WIFI_STA);
  delay(100);
  mojaMAC = WiFi.macAddress();
  Serial.println("🆔 MAC (WiFi radio, čisto za identitet): " + mojaMAC);

  // Provera da Ethernet i dalje radi posle WiFi.mode() poziva
  Serial.println("🔎 Ponovna provera IP posle WiFi.mode(): " + Ethernet.localIP().toString());
}

void loop() {
  esp_task_wdt_reset();
  delay(1000);
}