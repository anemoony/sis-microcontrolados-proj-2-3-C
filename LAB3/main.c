// main.c
// Desenvolvido para a placa EK-TM4C1294XL
// Integração de ADC, UART, Timer e Motor de Passo
// Prof. Guilherme Peron

#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include "tm4c1294ncpdt.h"

// ------------------------------------------------------------------------------// -------------------------------------------------------------------------------
void GPIO_Init(void);   
void ADC_Init(void);    
void Motor_Init(void);  
void Timer0A_Init(void); 
void PLL_Init(void);
void SysTick_Init(void);
void SysTick_Wait1ms(uint16_t);

uint32_t converte_ADC(void);
void meio_passo(float angulo_alvo, float *angulo_atual);
void passo_completo(uint32_t angulo_obj, bool horario, float *angulo_atual);

char Recepcao_UART(void);
void Transmissao_UART(unsigned char data);

// Flags do timer.c
extern volatile bool flag_ler_adc_200ms;
extern volatile bool flag_uart_1s;

// Variável que guarda a posicao do motor em graus
float posicao_angular_motor = 0.0; 

// Máquina de estados
typedef enum {
    ESTADO_IDLE,
    ESTADO_POTENCIOMETRO,
    ESTADO_TERMINAL
} EstadoSistema;

EstadoSistema estado_atual = ESTADO_IDLE;


// Função para enviar strings pra UART
void UART_PrintString(char *string) {
    int i = 0;
    while (string[i] != '\0') {
        Transmissao_UART(string[i]);
        i++;
    }
}


int main(void) 
{
    // 1. Inicialização
    SysTick_Init();
    GPIO_Init();    
    ADC_Init();    
    Motor_Init();   
    Timer0A_Init();
		PLL_Init();

    
    char buffer_rx[20]; // Buffer para recepção de comandos
    char buffer_tx[60]; // Buffer para formatar as strings de envio
    
    UART_PrintString("\r\nSistema em IDLE. Esperando comando…\r\n");
    UART_PrintString("Pressione 'P' para Potenciometro ou 'T' para Terminal.\r\n");

    while(1) 
    {
        // MÁQUINA DE ESTADOS PRINCIPAL (Sem leituras concorrentes no topo!)
        switch (estado_atual) 
        {
            // -------------------------------------------------------------------
            case ESTADO_IDLE:
                // No modo IDLE, monitoramos se o usuário escolhe um modo inicial
                if ((UART0_FR_R & 0x10) == 0) 
                {
                    char comando = (char)(UART0_DR_R & 0xFF);
                    if (comando == 'p' || comando == 'P') {
                        estado_atual = ESTADO_POTENCIOMETRO;
                        UART_PrintString("\r\n[MODO POTENCIOMETRO ATIVADO]\r\n");
                    } else if (comando == 't' || comando == 'T') {
                        estado_atual = ESTADO_TERMINAL;
                        UART_PrintString("\r\n[MODO TERMINAL ATIVADO]\r\n");
                       
                    }
                }
                break;

            // -------------------------------------------------------------------
            case ESTADO_POTENCIOMETRO:
            {
                static float angulo_alvo = 0.0f;

                if ((UART0_FR_R & 0x10) == 0) 
                {
                    char comando = (char)(UART0_DR_R & 0xFF);
                    if (comando == 't' || comando == 'T') {
                        estado_atual = ESTADO_TERMINAL;
                        UART_PrintString("\r\n[MODO TERMINAL ATIVADO]\r\n");
                        break;
                    }
                }

                //Le do ADC a cada 200ms
                if (flag_ler_adc_200ms) 
                {
										flag_ler_adc_200ms = false; // Limpa a flag
										UART_PrintString("LOUCURA"); 
                    uint32_t valor_adc = converte_ADC(); 
                    angulo_alvo = ((float)valor_adc * 360.0f) / 4095.0f;
										                
                }

                //Movimenta o motor
                meio_passo(angulo_alvo, &posicao_angular_motor); //VERIFICAR

                //Relatório no Terminal a cada 1 segundo
                if (flag_uart_1s) 
                {
                    flag_uart_1s = false; // Limpa a flag
                    uint32_t valor_print = converte_ADC(); 
                    
                    int p_graus = (int)posicao_angular_motor;
                    int p_decimos = (int)(posicao_angular_motor * 10.0f) % 10;
                    if (p_decimos < 0) p_decimos = -p_decimos;

                    sprintf(buffer_tx, "[POT] ADC: %04d | Posicao: %d.%d graus\r\n", 
                            valor_print, p_graus, p_decimos);
                            
                    UART_PrintString(buffer_tx);
									
                }
                break;
            }

            // -------------------------------------------------------------------
            case ESTADO_TERMINAL:
                // Monitora se o usuário começou a digitar uma string de comando
                if ((UART0_FR_R & 0x10) == 0) 
                { 
                    int i = 0;
                    char c;
                    
                    // Captura a linha de comando completa de forma segura
                    while (1) {
                        c = Recepcao_UART(); 
                        Transmissao_UART(c); // Ecoa o caractere na tela
                        
                        if (c == '\r' || c == '\n') {
                            buffer_rx[i] = '\0'; // Finaliza a string de texto
                            UART_PrintString("\n"); // Pula linha no terminal
                            break;
                        }
                        
                        if (i < 19) {
                            buffer_rx[i] = c;
                            i++;
                        }
                    }

                    if (i > 0) {
                        // VERIFICAÇÃO DE MUDANÇA DE ESTADO: Se o usuário digitou exatamente 'P' ou 'p'
                        if ((buffer_rx[0] == 'P' || buffer_rx[0] == 'p') && buffer_rx[1] == '\0') 
                        {
                            estado_atual = ESTADO_POTENCIOMETRO;
                            UART_PrintString("\r\n[MODO POTENCIOMETRO ATIVADO]\r\n");
                        } 
                        else 
                        {
                            // Interpretação normal do comando de ângulo (+180, -090, etc.)
                            bool sentido_horario = true;
                            uint32_t angulo_comando = 0;

                            if (buffer_rx[0] == '+') {
                                sentido_horario = true;
                                angulo_comando = atoi(&buffer_rx[1]);
                            } else if (buffer_rx[0] == '-') {
                                sentido_horario = false;
                                angulo_comando = atoi(&buffer_rx[1]);
                            } else {
                                sentido_horario = true;
                                angulo_comando = atoi(buffer_rx);
                            }

                            // Executa se o ângulo for válido
                            if (angulo_comando <= 360) {
                                passo_completo(angulo_comando, sentido_horario, &posicao_angular_motor);
                                
                                // Conversão segura de float para inteiros (evita HardFault)
                                int t_graus = (int)posicao_angular_motor;
                                int t_decimos = (int)(posicao_angular_motor * 10.0f) % 10;
                                if (t_decimos < 0) t_decimos = -t_decimos;

                                sprintf(buffer_tx, "-> Movimento concluido. Posicao atual: %d.%d graus\r\n", t_graus, t_decimos);
                                UART_PrintString(buffer_tx);
                            } else {
                                UART_PrintString("Erro: Angulo maximo e 360 graus.\r\n");
                            }
                            
                            UART_PrintString("\r\nDigite novo comando: \r\n");
                        }
                    }
                }
                break;
        }
    }
}
