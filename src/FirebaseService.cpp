#include <Arduino.h>
#include <WiFi.h>

#include <Firebase_ESP_Client.h>

#include "config.h"
#include "secrets.h"

#include "FirebaseService.h"


static FirebaseData fbdo;

static FirebaseAuth auth;

static FirebaseConfig config;

void initFirebase() {

    config.database_url = FIREBASE_HOST;

    config.signer.test_mode = true;

    Firebase.reconnectNetwork(true);

    fbdo.setBSSLBufferSize(4096, 1024);

    Firebase.begin(
        &config,
        &auth
    );

    Serial.println("[Firebase] Inisialisasi selesai");
}

bool isFirebaseReady() {

    return Firebase.ready();
}

bool sendToFirebase(const ElectricityData& data) {

    if (!data.isValid) {

        Serial.println("[Firebase] Data tidak valid");

        return false;
    }

    if (WiFi.status() != WL_CONNECTED) {

        Serial.println("[Firebase] WiFi terputus");

        return false;
    }

    if (!Firebase.ready()) {

        Serial.println("[Firebase] Belum siap");

        return false;
    }

    FirebaseJson json;

    json.set("voltage", data.voltage);
    json.set("current", data.current);
    json.set("power", data.power);
    json.set("energy", data.energy);
    json.set("frequency", data.frequency);
    json.set("pf", data.pf);

    bool success = Firebase.RTDB.setJSON(
        &fbdo,
        "/monitoring",
        &json
    );

    if (success) {

        Serial.println("[Firebase] Data berhasil dikirim");

        return true;

    } else {

        Serial.println("[Firebase] Pengiriman gagal:");

        Serial.println(fbdo.errorReason());

        return false;
    }
}