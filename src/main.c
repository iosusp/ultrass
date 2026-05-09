#include <zephyr/kernel.h>
#include <zephyr/device.h>
#include <pwm_z42.h>
#include "ultrassom.h"

#define MOD_GERAL 40000 

// Velocidades para ir reto (Base 40000)
uint16_t v_reto_esq = 4000; 
uint16_t v_reto_dir = 4000; 

int main(void) {
    // 1. Inicializa o Ultrassom (Configura TPM0 para 40000)
    ultrassom_init();

    // 2. Inicializa os outros Timers
    pwm_tpm_Init(TPM1, TPM_PLLFLL, MOD_GERAL, TPM_CLK, PS_128, EDGE_PWM);
    pwm_tpm_Init(TPM2, TPM_PLLFLL, MOD_GERAL, TPM_CLK, PS_128, EDGE_PWM);

    // 3. Configuração dos Motores
    pwm_tpm_Ch_Init(TPM0, 2, TPM_PWM_H, GPIOA, 5);  // Esq Frente
    pwm_tpm_Ch_Init(TPM0, 0, TPM_PWM_H, GPIOC, 1);  // Esq Trás
    pwm_tpm_Ch_Init(TPM0, 4, TPM_PWM_H, GPIOD, 4);  // Dir Frente
    pwm_tpm_Ch_Init(TPM1, 0, TPM_PWM_H, GPIOA, 12); // Dir Trás

    // LED de Status (Ligado indica que o código está rodando)
    pwm_tpm_Ch_Init(TPM2, 0, TPM_PWM_H, GPIOB, 18); 
    pwm_tpm_CnV(TPM2, 0, 5000); 

    printk("--- Modo Apenas Sensor de Distancia Ativo ---\n");

    while (1) {
        float dist = ultrassom_get_distancia();
        
        // Print para você ver no monitor serial se está medindo certo
        printk("Distancia: %d cm\n", (int)dist);

        if (dist > 0 && dist < 22) {
            // MUITO PERTO: RÉ
            pwm_tpm_CnV(TPM0, 2, 0);      pwm_tpm_CnV(TPM0, 0, 0);
            pwm_tpm_CnV(TPM0, 4, 0);      pwm_tpm_CnV(TPM1, 0, 0);
        }
        else if (dist >= 22 && dist <= 28.5) {
            // NO ALVO (20cm): PARADO
            pwm_tpm_CnV(TPM0, 2, 0);      pwm_tpm_CnV(TPM0, 0, 0);
            pwm_tpm_CnV(TPM0, 4, 0);      pwm_tpm_CnV(TPM1, 0, 0);
        }
        else if (dist > 28.5 && dist < 400.0) {
            // LONGE: VAI RETO
            pwm_tpm_CnV(TPM0, 2, v_reto_esq); pwm_tpm_CnV(TPM0, 0, 0);
            pwm_tpm_CnV(TPM0, 4, v_reto_dir); pwm_tpm_CnV(TPM1, 0, 0);
        }
        else {
            // Caso de erro (leitura 0 ou 400): Por segurança, PARA.
            pwm_tpm_CnV(TPM0, 2, 0);      pwm_tpm_CnV(TPM0, 0, 0);
            pwm_tpm_CnV(TPM0, 4, 0);      pwm_tpm_CnV(TPM1, 0, 0);
        }

        k_msleep(50); // Delay curto para resposta rápida
    }
    return 0;
}