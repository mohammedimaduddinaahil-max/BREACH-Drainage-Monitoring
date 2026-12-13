#define ENABLE_USER_AUTH
#define ENABLE_DATABASE

#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <FirebaseClient.h>

//Wifi details 

#define WIFI_SSID "xxxxxxx"
#define WIFI_PASSWORD "xxxxxxx"

//Firebase Details

#define API_KEY "xxxxxxxxxxx"
#define USER_EMAIL "xxxxxxxxxxx"
#define USER_PASSWORD "xxxxxxx"
#define DATABASE_URL "xxxxxxxxxxxx"

//Authentication Details

UserAuth user_auth(API_KEY, USER_EMAIL, USER_PASSWORD);
FirebaseApp app;

WiFiClientSecure ssl_client;

using AsyncClient = AsyncClientClass;

AsyncClient async_client(ssl_client); 

RealtimeDatabase Database;
 
bool firebaseInitialized = false;

void processData(AsyncResult &aResult);

const int trigpin_upstream = 18;

const int echopin_upstream = 34;

const int trigpin_downstream = 19;

const int echopin_downstream = 35;

const int red_led = 27;

const int yellow_led = 26;

const int green_led = 25;

const int white_led = 22;

unsigned long previousUpload = 0;

const unsigned long uploadInterval = 10000;

String blockage_status = "Unknown";


void setup() {
 pinMode(trigpin_upstream, OUTPUT);
 
 pinMode(echopin_upstream, INPUT);

 pinMode(trigpin_downstream,OUTPUT);

 pinMode(echopin_downstream, INPUT);

 pinMode(red_led, OUTPUT);

 pinMode(yellow_led, OUTPUT);

 pinMode(green_led, OUTPUT);

 pinMode(white_led, OUTPUT);


 Serial.begin(115200);

 Serial.println("B.R.E.A.C.H INITIALIZED");

 Serial.println("Both Sensors Ready");

 WiFi.mode(WIFI_STA);
 WiFi.setAutoReconnect(true);
 WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

 ssl_client.setInsecure();

 Serial.println("Wi-Fi Conection started ");

 digitalWrite(red_led, LOW);
 digitalWrite(yellow_led, LOW);
 digitalWrite(green_led, LOW);

 digitalWrite(white_led, LOW);

}
void loop() {
// WIFI SETUP
if (WiFi.status() ==  WL_CONNECTED && !firebaseInitialized)
{

  Serial.println("WIFI CONNECTED");

  initializeApp(
    async_client,
    app,
    getAuth(user_auth),
    processData,
    "authTask"
  );
  app.getApp<RealtimeDatabase>(Database);

  Database.url(DATABASE_URL);

  firebaseInitialized = true;

  Serial.println("FIREBASE INITIALIZATION STARTED");

}

if (firebaseInitialized){

  app.loop();
}
 unsigned long duration_upstream;
 unsigned long duration_downstream; 

 float water_depth_upstream = 0;
 float water_depth_downstream = 0;

 bool upstream_valid = false;
 bool downstream_valid = false;

 float water_level_difference;

 // SENSOR 1 - UPSTREAM

 digitalWrite(trigpin_upstream, LOW);
 delayMicroseconds(2);

 digitalWrite(trigpin_upstream, HIGH); 

 delayMicroseconds(10); 

 digitalWrite(trigpin_upstream, LOW);

 delayMicroseconds(2);

 duration_upstream = pulseIn(echopin_upstream, HIGH, 30000UL);

 if(duration_upstream == 0){

  upstream_valid = false;

 }
 else{

  upstream_valid = true;
 }

 if (duration_upstream == 0) { 
  Serial.println(" Upstream: NO ECHO RECEIVED");
 }else {
 
 float distance_upstream;

 distance_upstream = duration_upstream * 0.0343 / 2;

 water_depth_upstream = 13 - distance_upstream;

 Serial.print("Upstream Distance:");
 Serial.print(distance_upstream); 
 Serial.println("cm");

 Serial.print(" Water Depth upsteam :");
 Serial.print(water_depth_upstream);
 Serial.println("cm");
 
 }
 

 delay(60);
 
 // SENSOR 2 DOWNSTREAM 

  digitalWrite(trigpin_downstream, LOW);
  delayMicroseconds(2);

 digitalWrite(trigpin_downstream, HIGH); 

 delayMicroseconds(10); 

 digitalWrite(trigpin_downstream, LOW);

 delayMicroseconds(2);

 duration_downstream = pulseIn(echopin_downstream, HIGH, 30000UL);

if(duration_downstream == 0){

  downstream_valid = false;

 }
 else{

  downstream_valid = true;
 }

 if (duration_downstream == 0) { 
  Serial.println("Downstream: NO ECHO RECEIVED");
 }
 else {
 
 downstream_valid = true;
 float distance_downstream;
 

 distance_downstream = duration_downstream * 0.0343 / 2;

 water_depth_downstream = 13 - distance_downstream;

 Serial.print("Downstream Distance:");
 Serial.print(distance_downstream); 
 Serial.println("cm"); 

 Serial.print("Water Depth downstream:");
 Serial.print(water_depth_downstream);
 Serial.println("cm");
 
 } 


 Serial.println("----------------------");

 delay(60);

 Serial.print("UPSTREAM VALID:");
 Serial.println(upstream_valid);

 Serial.print("DOWNSTREAM VALID:");
 Serial.println(downstream_valid);


 if (upstream_valid && downstream_valid){

  Serial.println("-----DEBUG-----");

  Serial.print("UPSTREAM DEPTH: ");
  Serial.println(water_depth_upstream);

  Serial.print("DOWNSTREAM DEPTH: ");
  Serial.println(water_depth_downstream);


  water_level_difference = water_depth_upstream - water_depth_downstream; 
 
 Serial.print("CALCULATED DIFFERENCE: ");
 Serial.println(water_level_difference);
  Serial.print("WATER LEVEL DIFFERENCE");
  Serial.print(water_level_difference);
  Serial.println("cm");
 
 }
 else {
  Serial.println("CANNOT CALCULATE: SENSOR ERROR");

 digitalWrite(red_led, LOW);
 digitalWrite(yellow_led, LOW);
 digitalWrite(green_led, LOW);

  
 }

 // WATER LEVEL ANALYSIS 
 if (!upstream_valid || !downstream_valid){

  Serial.println("SENSOR ERROR"); 

 blockage_status = "Sensor Error";

 digitalWrite(red_led, LOW);
 digitalWrite(yellow_led, LOW);
 digitalWrite(green_led, LOW);
 digitalWrite(white_led, LOW);

  
 }

 else { 

 if  (water_level_difference >= 3) { 

 blockage_status = "Critical";

  Serial.println("CRITICAL BLOCKAGE");
 digitalWrite(red_led, HIGH);
 digitalWrite(yellow_led, LOW);
 digitalWrite(green_led, LOW);
 digitalWrite(white_led, LOW);
 }
 else if (water_level_difference >= 1.5) {
  
  blockage_status = "Warning";
  
  Serial.println("POTENTIAL BLOCKAGE");

 digitalWrite(red_led, LOW);
 digitalWrite(yellow_led, HIGH);
 digitalWrite(green_led, LOW);
 digitalWrite(white_led, LOW);
 }
 else if (water_level_difference > 0.5) {

  blockage_status = "Need to Monitor";

 Serial.println("NEED TO MONITOR");

 digitalWrite(red_led, LOW);
 digitalWrite(yellow_led, LOW);
 digitalWrite(green_led, LOW);
 digitalWrite(white_led, HIGH);

 }

 else if (water_level_difference >= 0 && water_level_difference <= 0.5) {

  blockage_status = "Normal";

  Serial.println("FLOW COMPLETELY NORMAL");

 digitalWrite(red_led, LOW);
 digitalWrite(yellow_led, LOW);
 digitalWrite(green_led, HIGH);
 digitalWrite(white_led, LOW);
 }

 else if (water_level_difference < 0){

  blockage_status = "Reverse Level Difference";

 digitalWrite(red_led, LOW);
 digitalWrite(yellow_led, LOW);
 digitalWrite(green_led, LOW);
 digitalWrite(white_led, LOW);

 }
 else{
   blockage_status = "unexpected";
  Serial.println("UNEXPECTED NEGETIVE DIFFERENCE "); 

 digitalWrite(red_led, LOW);
 digitalWrite(yellow_led, LOW);
 digitalWrite(green_led, LOW);
 digitalWrite(white_led, LOW);

 }

 }


// DATABASE 

// DATABASE

if (millis() - previousUpload >= uploadInterval) {

  if (app.ready()) {

    Serial.println("FIREBASE AUTHENTICATED");
    Serial.println("Sending Information to Firebase");

    // 1. ALWAYS upload sensor validity

    Database.set<bool>(
      async_client,
      "/BREACH/Device_01/Sensors/upstream_valid",
      upstream_valid,
      processData,
      "Upstream_valid_upload"
    );

    Database.set<bool>(
      async_client,
      "/BREACH/Device_01/Sensors/downstream_valid",
      downstream_valid,
      processData,
      "Downstream_valid_upload"
    );

    // 2. ALWAYS upload blockage status

    Database.set<String>(
      async_client,
      "/BREACH/Device_01/Sensors/Blockage_status",
      blockage_status,
      processData,
      "Blockage_status_upload"
    );

    // 3. Upload water readings ONLY when both sensors are valid

    if (upstream_valid && downstream_valid &&
        water_depth_upstream >= 0 && water_depth_upstream <= 13 &&
        water_depth_downstream >= 0 && water_depth_downstream <= 13) {

      Database.set<float>(
        async_client,
        "/BREACH/Device_01/Sensors/Upstream_depth",
        water_depth_upstream,
        processData,
        "Upstream_depth_upload"
      );

      Database.set<float>(
        async_client,
        "/BREACH/Device_01/Sensors/Downstream_depth",
        water_depth_downstream,
        processData,
        "Downstream_depth_upload"
      );

      Database.set<float>(
        async_client,
        "/BREACH/Device_01/Sensors/Water_level_difference",
        water_level_difference,
        processData,
        "Water_level_difference_upload"
      );
    }
  }

  previousUpload = millis();
}


}

void processData(AsyncResult &aResult)
{
  // 1. Result available or not
  if (!aResult.isResult())
        return;
  // 2. Checking for Errors
  if (aResult.isError()){
    Serial.print("FIREBASE ERROR");
    Serial.println(aResult.error().message());
  }
  // 3. Check For Event Imformation
  if (aResult.isEvent()){
    Serial.print("FIREBASE EVENT");
    Serial.println(aResult.eventLog().message());

    Serial.print("TASK ID: ");
    Serial.println(aResult.uid().c_str());
  }
  // 4. Check for debugging Info
   if (aResult.isDebug()){
    Serial.print("FIREBASE DEBUG: ");
    Serial.println(aResult.debug().c_str());
    
  }
  // 5.Check for Payload
  if (aResult.available()){
    Serial.print("FIREBASE PAYLOAD");
    Serial.println(aResult.c_str());
  }
}