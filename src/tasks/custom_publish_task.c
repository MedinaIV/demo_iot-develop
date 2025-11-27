/**
 * @file custom_publish_task.c
 * @brief Implementação da task de publicação de dados customizados
 *
 * @author Moacyr Francischetti Correa
 * @date 2025
 */

#include "esp_random.h"
#include "tasks/custom_publish_task.h"
#include "services/mqtt_system.h"
#include "esp_log.h"
#include <stdio.h>

static const char *TAG = "CUSTOM_PUB_TASK";

void custom_publish_task(void *pvParameters)
{
    ESP_LOGI(TAG, "Task de publicacao customizada iniciada (Simulacao de Sensores)");

    while (1)
    {
        /* Aguardar intervalo de publicação */
        vTaskDelay(pdMS_TO_TICKS(CUSTOM_PUBLISH_INTERVAL_MS));

        /* Verificar se MQTT está conectado antes de publicar */
        if (mqtt_system_is_connected())
        {
            /* Simulação de Luminosidade (0 a 10) */
            int luminosidade = esp_random() % 11;
            char lum_msg[16];
            snprintf(lum_msg, sizeof(lum_msg), "%d", luminosidade);
            
            mqtt_publish_data(MQTT_TOPIC_LUMINOSITY, lum_msg, 0, 0, false);
            ESP_LOGI(TAG, "Luminosidade simulada: %d", luminosidade);

            /* Simulação de Temperatura (-3 a 45) */
            int temperatura = (esp_random() % 49) - 3;
            char temp_msg[16];
            snprintf(temp_msg, sizeof(temp_msg), "%d", temperatura);

            mqtt_publish_data(MQTT_TOPIC_TEMPERATURE, temp_msg, 0, 0, false);
            ESP_LOGI(TAG, "Temperatura simulada: %d", temperatura);
        }
        else
        {
            ESP_LOGW(TAG, "MQTT desconectado, aguardando reconexao...");
        }
    }

    /* Task nunca deve chegar aqui */
    vTaskDelete(NULL);
}
