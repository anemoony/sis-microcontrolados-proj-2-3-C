// ADC.c
// Desenvolvido para a placa EK-TM4C1294XL
#include <stdint.h>
#include "tm4c1294ncpdt.h"

#define GPIO_PORTE  (0x0010) // bit 4 (0001 0000) para o clock do Porto E
void UART_PrintString(char *string);

void ADC_Init(void)
{
    // 1. Habilitar o clock no módulo GPIO e esperar ficar pronto
    SYSCTL_RCGCGPIO_R |= GPIO_PORTE; 
    while((SYSCTL_PRGPIO_R & GPIO_PORTE) == 0){}; 

    // CORREÇÃO: Alterado de _AHB_ para o registrador padrão APB
    // 2. Habilitar a funcionalidade analógica APENAS no Pino PE4 (Bit 4 = 0x10)
    GPIO_PORTE_AHB_AMSEL_R |= 0x10;

    // 3. Escolher o pino PE4 como entrada (Bit 4 = 0)
    GPIO_PORTE_AHB_DIR_R &= ~0x10;

    // 4. Habilitar função alternativa no pino PE4 (Bit 4 = 1)
    GPIO_PORTE_AHB_AFSEL_R |= 0x10;

    // 5. Desabilitar a função digital APENAS no pino PE4 (Bit 4 = 0)
    GPIO_PORTE_AHB_DEN_R &= ~0x10;

    // 6a. Habilitar o clock no módulo ADC0
    SYSCTL_RCGCADC_R |= 0x01; 
    
    // 6b. Esperar o ADC0 ficar pronto
    while((SYSCTL_PRADC_R & 0x01) == 0){};

    // 7. Escolher a máxima taxa de amostragem (1MSPS para o valor 0x07 no TM4C1294)
    ADC0_PC_R = 0x07;
    
    // 8. Configurar a prioridade dos sequenciadores
    ADC0_SSPRI_R = 0x0213;

    // 9. Desabilitar o sequenciador SS3 para configuração
    ADC0_ACTSS_R &= ~0x0008;
    
    // 10. Configurar o tipo de gatilho para Software (0x0) no SS3
    ADC0_EMUX_R &= ~0xF000; // Limpa os bits de gatilho do SS3 (bits 12 a 15)

    // 11. Mapear o SS3 para ler o canal AIN9 (PE4)
    ADC0_SSMUX3_R = 0x9;
        
    // 12. Configurar os bits de controle (IE0 e END0) -> 0x6
    ADC0_SSCTL3_R = 0x0006;
    
    // 13. Desabilitar interrupções no ADCIM para este sequenciador
    ADC0_IM_R &= ~0x0008;
    
    // 14. Habilitar o sequenciador SS3
    ADC0_ACTSS_R |= 0x0008; 
}    

// Função de conversão (Sua lógica perfeita, apenas organizada)
uint32_t converte_ADC(void) 
{
    uint32_t conversao;

    // Inicia o gatilho de SW no SS3
    ADC0_PSSI_R = 0x08;
    
    // Polling
    while((ADC0_RIS_R & 0x08) == 0){UART_PrintString("1\n");}
    
    // Lê o valor de 12 bits da FIFO3
    conversao = (ADC0_SSFIFO3_R & 0x0FFF); 
    UART_PrintString("2\n");
    // ACK
    ADC0_ISC_R = 0x08;
        
    return conversao;
}
