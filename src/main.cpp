// Free Reading + Games ESP32 portal.
// Serves the contents of LittleFS (the data/ directory uploaded separately)
// over an open WiFi access point. Acts as a captive portal so that any device
// connecting sees the site immediately.

#include <WiFi.h>
#include <DNSServer.h>
#include <ESPAsyncWebServer.h>
#include <LittleFS.h>

// SoftAP config — devices see this SSID in their WiFi list.
// UTF-8 emoji in SSID: 📖 = F0 9F 93 96, 🎮 = F0 9F 8E AE.
static const char* AP_SSID = "\xF0\x9F\x93\x96" "FreeReading+Games!" "\xF0\x9F\x8E\xAE";
static const char* AP_PASS = nullptr;   // nullptr = open network, no password

DNSServer     dnsServer;
AsyncWebServer server(80);

// List of well-known URLs the various OSes hit on connect to test for a
// captive portal. We redirect them all to our root so the browser pops open.
static const char* CAPTIVE_PROBES[] = {
  "/generate_204",          // Android
  "/gen_204",
  "/hotspot-detect.html",   // iOS / macOS
  "/library/test/success.html",
  "/connecttest.txt",       // Windows
  "/ncsi.txt",
  "/redirect",
  "/success.txt",
  "/canonical.html"         // Firefox
};

void setup() {
  Serial.begin(115200);
  delay(200);
  Serial.println("\n--- Boot ---");

  // Mount LittleFS so the web server can read files from data/.
  if (!LittleFS.begin(true)) {
    Serial.println("LittleFS mount failed!");
    return;
  }
  Serial.printf("LittleFS: %u / %u bytes used\n",
                LittleFS.usedBytes(), LittleFS.totalBytes());

  // Bring up the access point. WiFi.persistent(false) keeps NVS from
  // remembering old SSID/config across reboots — our source is the source.
  WiFi.persistent(false);
  WiFi.mode(WIFI_AP);
  WiFi.softAP(AP_SSID, AP_PASS);
  IPAddress apIP = WiFi.softAPIP();
  Serial.print("AP started, IP: ");
  Serial.println(apIP);

  // DNS server: answer EVERY hostname query with our IP. This is what makes
  // captive portals work — every domain the device looks up resolves to us.
  dnsServer.start(53, "*", apIP);

  // Serve everything in LittleFS at the root URL. index.html is the default.
  server.serveStatic("/", LittleFS, "/")
        .setDefaultFile("index.html")
        .setCacheControl("max-age=600");   // cache static assets in client browsers

  // Each OS's captive-portal probe URL → serve a tiny landing page that
  // tells the user to tap to open the real browser. The OS's sandboxed
  // captive-portal mini-browser can't handle our full site reliably
  // (no localStorage, restricted JS, popup keeps auto-closing). So we
  // make the popup contain ONE button → tap → real browser opens.
  for (const char* probe : CAPTIVE_PROBES) {
    server.on(probe, HTTP_GET, [apIP](AsyncWebServerRequest *r) {
      r->redirect(String("http://book.club/portal.html"));
    });
  }

  // Anything else missing → also redirect to root.
  server.onNotFound([apIP](AsyncWebServerRequest *r) {
    r->redirect(String("http://book.club/"));
  });

  server.begin();
  Serial.println("HTTP server up on port 80");
}

void loop() {
  // DNSServer is the only thing in loop — the async web server runs on its
  // own task via AsyncTCP.
  dnsServer.processNextRequest();
}
