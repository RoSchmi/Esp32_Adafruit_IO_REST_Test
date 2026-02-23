#include <Arduino.h>
#include "config_secret.h"
//#include "AdafruitIO_WiFi.h"
#include <esp_wifi.h>
#include <WiFi.h>
#include "WiFiClient.h"
#include "WiFiClientSecure.h"
#include "HTTPClient.h" 

#define WIFI_SSID      IOT_CONFIG_WIFI_SSID
#define WIFI_PASS      IOT_CONFIG_WIFI_PASSWORD

#define IO_USERNAME    ADAFRUIT_CONFIG_ACCOUNT_NAME 
#define IO_KEY         ADAFRUIT_CONFIG_ACCOUNT_KEY 

String feed = "temperature";

// Init the Secure client object
#define TRANSPORT_PROTOCOL 1

#if TRANSPORT_PROTOCOL == 1
    static WiFiClientSecure wifi_client;
  #else
    static WiFiClient wifi_client;
  #endif

// function forward declaration
bool connect_Wifi(const char * ssid, const char *  key);

void setup() {
  Serial.begin(115200);
  delay(6000);
  Serial.println("\r\nVor connect");
  Serial.println("\r\nVor connect");
  
  if (connect_Wifi(WIFI_SSID, WIFI_PASS))
  {
    Serial.println("Now Success!!  WL_connected");
  }

  Serial.println("Connected to router");

  HTTPClient http;

  String url = "https://io.adafruit.com/api/v2/" + (String)IO_USERNAME + "/feeds/" + feed + "/data"; http.begin(url); 
  http.addHeader("Content-Type", "application/json"); 
  http.addHeader("X-AIO-Key", IO_KEY); 
  String payload = "{\"value\": 23.5}"; 
  int httpCode = http.POST(payload); 
  Serial.println(httpCode); 
  Serial.println(http.getString()); http.end();
  
}
void loop() {
 
}

// establish the connection to an Wifi Access point
boolean connect_Wifi(const char *ssid, const char * password)
{
  // Establish connection to the specified network until success.
  // Important to disconnect in case that there is a valid connection
  WiFi.disconnect();
  Serial.println("Connecting to ");
  Serial.println(ssid);
  delay(500);
  //Start connecting (done by the ESP in the background)
  
  #if USE_WIFI_STATIC_IP == 1
  IPAddress presetIp(192, 168, 1, 83);
  IPAddress presetGateWay(192, 168, 1, 1);
  IPAddress presetSubnet(255, 255, 255, 0);
  IPAddress presetDnsServer1(8,8,8,8);
  IPAddress presetDnsServer2(8,8,4,4);

  WiFi.config(presetIp, presetGateWay, presetDnsServer1, presetDnsServer2);
  #endif

  WiFi.begin(ssid, password, 6);
  // read wifi Status
  wl_status_t wifi_Status = WiFi.status();  
  int n_trials = 0;
  // loop while waiting for Wifi connection
  // run only for 5 trials.
  while (wifi_Status != WL_CONNECTED && n_trials < 5) {
    // Check periodicaly the connection status using WiFi.status()
    // Keep checking until ESP has successfuly connected
    // or maximum number of trials is reached
    wifi_Status = WiFi.status();
    n_trials++;
    switch(wifi_Status){
      case WL_NO_SSID_AVAIL:
          Serial.println("[ERR] SSID not available");
          break;
      case WL_CONNECT_FAILED:
          Serial.println("[ERR] Connection failed");
          break;
      case WL_CONNECTION_LOST:
          Serial.println("[ERR] Connection lost");
          break;
      case WL_DISCONNECTED:
          Serial.println("[ERR] WiFi disconnected");
          break;
      case WL_IDLE_STATUS:
          Serial.println("[ERR] WiFi idle status");
          break;
      case WL_SCAN_COMPLETED:
          Serial.println("[OK] WiFi scan completed");
          break;
      case WL_CONNECTED:
          Serial.println("[OK] WiFi connected");
          break;
      default:
          Serial.println("[ERR] unknown Status");
          break;
    }
    delay(500);
  }
  if(wifi_Status == WL_CONNECTED){
    // connected
    Serial.print("IP address: ");
    Serial.println(WiFi.localIP());
    return true;
  } else {
    // not connected
    Serial.println("");
    Serial.println("[ERR] unable to connect Wifi");
    return false;
  }
}

