void setup() {
    Serial.begin(115200);      // USB monitor
    Serial1.begin(115200);     // UART to nRF

    pinMode(A1, INPUT);

    delay(2000);
    Serial.println("Argon temperature sender started");
}

void loop() {
    int raw = analogRead(A1);
    float voltage = raw * 3.3 / 4095.0;

    Serial.printlnf("RAW:%d,VOLTAGE:%.3f", raw, voltage);
    Serial1.printlnf("RAW:%d,VOLTAGE:%.3f", raw, voltage);

    delay(1000);
}
