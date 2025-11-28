#include <esp_now.h> //bibliotecas necessarias para o ESP NOW
#include <WiFi.h>

//ESP SLAVE


//declarando pinos dos leds

const int led1 = 5;

const int led2 = 8;

const int led3 = 9;



volatile bool ligarLeds = false; //leds comecam desligados



//parte em relacao ao recebimento de mensagem do ESP NOW

//funcao de callback

//aqui, o esp recebe a mensagem bruta e converte para um numero inteiro

void OnDataRecv(const esp_now_recv_info *recv_info, const uint8_t *incomingData, int len) {

  //aqui, a mensagem crua recebeido eh reconstruida como um inteiro
  int mensagemRecebida;
  memcpy(&mensagemRecebida, incomingData, sizeof(mensagemRecebida));


  Serial.print("bytes recebidos: ");

  Serial.println(len); //se foi recebido o numero 1, sendo um unico inteiro, deve mostrar o recebimento de 4 bytes. senao, algo esta errado


//se receber a mensagem 1, que so eh enviada quando o sensor no esp master esta em estado 1, os leds devem ligar

  if (mensagemRecebida == 1) {

    ligarLeds = true;

  }

}



void setup() {

  Serial.begin(115200);

  delay(4000); // Atraso para a USB conectar

  Serial.println("ESP SLAVE INICIADO");


  pinMode(led1, OUTPUT);

  pinMode(led2, OUTPUT);

  pinMode(led3, OUTPUT);


  WiFi.mode(WIFI_STA);
  

  if (esp_now_init() != ESP_OK) {

    Serial.println("erro ao inicializar ESP NOW");

    return;

  }

  esp_now_register_recv_cb(OnDataRecv);

//mensagem so vai aparecer se tudo estiver certinho no ESP NOW!

  Serial.println("aguardando sinal...");

}

void loop() {

  if (ligarLeds) {

    Serial.println("sinal recebido com sucesso!");

//pisca LEDS tres vezes

    for (int i = 0; i < 3; i++) {

      digitalWrite(led1, HIGH);

      digitalWrite(led2, HIGH);

      digitalWrite(led3, HIGH);

      delay(200);
  //pequeno delay para desliga-los

      digitalWrite(led1, LOW);

      digitalWrite(led2, LOW);

      digitalWrite(led3, LOW);

      delay(200);
 //esp acusa fim do ciclo     

    }

    Serial.println("fim");

    //desliga LEDs novamente, e o slave espera um novo sinal para ligar

    ligarLeds = false;

  }

  //pequeno delay pra nao sobrecarregar

  delay(10);
}
