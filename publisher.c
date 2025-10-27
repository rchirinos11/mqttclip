#include "MQTTClient.h"
#include "clip.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ADDRESS "tcp://server.lan:1883"
#define CLIENTID "mypublisher"
#define TOPIC "test/topic"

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

  conn_opts.keepAliveInterval = 20;
  conn_opts.cleansession = 1;

  if ((rc = MQTTClient_connect(client, &conn_opts)) != MQTTCLIENT_SUCCESS) {
    printf("Failed to connect, return code %d\n", rc);
    exit(EXIT_FAILURE);
  }

  char *payload = get_clipboard();
  MQTTClient_publish(client, TOPIC, strlen(payload), payload, 1, 0, NULL);
  puts("Message published");

  MQTTClient_disconnect(client, 10000);
  MQTTClient_destroy(&client);
  return 0;
}
