#include "MQTTClient.h"
#include "clip.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ADDRESS "tcp://server.lan:1883"
#define CLIENTID "mysubscriber"
#define TOPIC "test/topic"

volatile MQTTClient_deliveryToken deliveredtoken;
void delivered(void *context, MQTTClient_deliveryToken dt) {
  printf("Message with token value %d delivery confirmed\n", dt);
  deliveredtoken = dt;
}

int msgarrvd(void *context, char *topicName, int topicLen,
             MQTTClient_message *message) {
  printf("Message arrived\n");
  printf("     topic: %s\n", topicName);
  printf("   message:[[%.*s]]\n", message->payloadlen,
         (char *)message->payload);
  update_clipboard((char *)message->payload);
  MQTTClient_freeMessage(&message);
  MQTTClient_free(topicName);
  return 1;
}

void connlost(void *context, char *cause) {
  printf("\nConnection lost\n");
  printf("     cause: %s\n", cause);
}

int main() {
  MQTTClient client;
  MQTTClient_connectOptions conn_opts = MQTTClient_connectOptions_initializer;

  int rc;
  if ((rc = MQTTClient_create(&client, ADDRESS, CLIENTID,
                              MQTTCLIENT_PERSISTENCE_NONE, NULL)) !=
      MQTTCLIENT_SUCCESS) {
    printf("Failed to create client, return code %d\n", rc);
    exit(EXIT_FAILURE);
  }

  if ((rc = MQTTClient_setCallbacks(client, NULL, connlost, msgarrvd,
                                    delivered)) != MQTTCLIENT_SUCCESS) {
    printf("Failed to set callbacks, return code %d\n", rc);
    exit(EXIT_FAILURE);
  }

  conn_opts.keepAliveInterval = 20;
  conn_opts.cleansession = 1;
  if ((rc = MQTTClient_connect(client, &conn_opts)) != MQTTCLIENT_SUCCESS) {
    printf("Failed to connect, return code %d\n", rc);
    exit(EXIT_FAILURE);
  }

  printf("Subscribing to topic %s\nfor client %s using QoS%d\n\n"
         "Press Q<Enter> to quit\n\n",
         TOPIC, CLIENTID, 1);

  if ((rc = MQTTClient_subscribe(client, TOPIC, 1)) != MQTTCLIENT_SUCCESS) {
    printf("Failed to subscribe, return code %d\n", rc);
  } else {
    int c;
    do {
      c = getchar();
    } while (c != 'Q' && c != 'q');

    if ((rc = MQTTClient_unsubscribe(client, TOPIC)) != MQTTCLIENT_SUCCESS) {
      printf("Failed to unsubscribe, return code %d\n", rc);
      rc = EXIT_FAILURE;
    }
  }

  if ((rc = MQTTClient_disconnect(client, 10000)) != MQTTCLIENT_SUCCESS) {
    printf("Failed to disconnect, return code %d\n", rc);
    rc = EXIT_FAILURE;
  }
  MQTTClient_destroy(&client);
}
