
#include <esp_now.h> //bibliotecas necessarias para o protocolo ESP NOW

#include <WiFi.h>


//declaracao do pino do sensor

const int sensorPin = 4;


//MAC ADRESS do ESP32 slave

//nessa parte, eh definido o protocolo esp now

uint8_t broadcastAddress[] = {0x8C, 0xD0, 0xB2, 0xA8, 0x3D, 0x13};

esp_now_peer_info_t peerInfo;



const long sendInterval = 5000;

unsigned long lastSendTime = 0;



void OnDataSent(const wifi_tx_info_t *tx_info, esp_now_send_status_t status) {

  Serial.print("status: ");

  Serial.println(status == ESP_NOW_SEND_SUCCESS ? "sucesso" : "erro");

}



void setup() {

  Serial.begin(115200);

  // atraso para garantir que a USB conectou antes de falar

  delay(4000);

  Serial.println("ESP MASTER INICIADO");

  pinMode(sensorPin, INPUT);

  WiFi.mode(WIFI_STA);


  if (esp_now_init() != ESP_OK) {

    Serial.println("erro ao inicializar ESP NOW");

    return;

  }

  esp_now_register_send_cb(OnDataSent);


  memcpy(peerInfo.peer_addr, broadcastAddress, 6);

  peerInfo.channel = 0;  

  peerInfo.encrypt = false;


  if (esp_now_add_peer(&peerInfo) != ESP_OK) {

    Serial.println("falha no peer");

    return;

  }

//mensagem so vai aparecer se tiver tudo certinho no ESP NOW!

  Serial.println("comunicacao no sensor foi um sucesso!");

}

void loop() {

  int sensorState = digitalRead(sensorPin);


  Serial.print("estado do sensor: ");

  Serial.println(sensorState);

  unsigned long currentTime = millis();
  

  if (sensorState == HIGH && (currentTime - lastSendTime > sendInterval)) {

    Serial.println("movimento detectado!");

    //envia mensagem para o esp slave

    int mensagem = 1;

    esp_err_t result = esp_now_send(broadcastAddress, (uint8_t *)&mensagem, sizeof(mensagem));
    

    if (result == ESP_OK) {

      Serial.println("enviado com sucesso! :)");

    } else {

      Serial.println("erro no envio :(");

    }

    lastSendTime = currentTime;

  }

  delay(50);
}
