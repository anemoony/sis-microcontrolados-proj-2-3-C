//motor.c
//usar o ULN2003 no PORT H
//o pulso para acionar o motor é low
//o delay entre os acionamentos deve ser de 5 msegundos

#include <stdint.h>
#include "tm4c1294ncpdt.h"
#include <stdbool.h>

#define GPIO_PORTH (0x0080) //bit 7 1000 0000
void SysTick_Wait1ms(uint16_t);
void SysTick_Init(void);



// -------------------------------------------------------------------------------
//PHO - L1
//PH1 - L2
//PH2 - L3
//PH3 - L4
#define GPIO_PORTH  (0x0080) // Bit 7: 1000 0000 (Port H é o oitavo port: A=1, B=2... H=8)

void Motor_Init(void)
{
    //1a. Ativar o clock para a porta setando o bit correspondente no registrador RCGCGPIO
	SYSCTL_RCGCGPIO_R |= (GPIO_PORTH);
	//1b.   após isso verificar no PRGPIO se a porta está pronta para uso.
  while((SYSCTL_PRGPIO_R & (GPIO_PORTH)) != (GPIO_PORTH) ){};
	
	// 2. Limpar o AMSEL para desabilitar a analógica
	GPIO_PORTH_AHB_AMSEL_R = 0x00;
		
	// 3. Limpar PCTL para selecionar o GPIO
	GPIO_PORTH_AHB_PCTL_R = 0x00;

	// 4. DIR para 0 se for entrada, 1 se for saída
	GPIO_PORTH_AHB_DIR_R = 0x0F; //1111
		
	// 5. Limpar os bits AFSEL para 0 para selecionar GPIO sem função alternativa	
	GPIO_PORTH_AHB_AFSEL_R = 0x00; 
		
	// 6. Setar os bits de DEN para habilitar I/O digital	
	GPIO_PORTH_AHB_DEN_R |= 0x0F;   //Bit0 e bit1
	
	// 7. Habilitar resistor de pull-up interno, setar PUR para 1
	GPIO_PORTH_AHB_PUR_R = 0x00;
	GPIO_PORTH_AHB_DATA_R &= ~0x0F;
	//
}

// Contantes para meio passo, 0 liga a bobina
//uma ou duas bobinas ligadas
const uint8_t meio_passo_H[8] = {
    0x0E, // 1110 
    0x0C, // 1100 
    0x0D, // 1101 
    0x09, // 1001 
    0x0B, // 1011 
    0x03, // 0011 
    0x07, // 0111 
    0x06  // 0110 
};

const uint8_t passo_completo_H[4] = {
    0x0C, // 1100 
    0x09, // 1001 
    0x03, // 0011 
    0x06  // 0110 (
};


//Função para modo potenciometro que recebe ADC e se move para o angulo lido
//4096 passos
//Entrada: angulo_alvo (conversao de adc) e angulo_atual
//Saída: não tem
void meio_passo(float angulo_alvo, float *angulo_atual)
{
    static int posicao = 0;             
    float angulo_passo = 360.0*4096.0/4095;
    
    // Se o angulo atual for maior que o lido da 1 passo anti-horário
    if(*angulo_atual > angulo_alvo + angulo_passo) { 
        posicao = (posicao - 1 + 8) % 8;  
        *angulo_atual -= angulo_passo; 
    }
    // Se for menor da 1 passo horário
    else if(*angulo_atual < angulo_alvo - angulo_passo) {
        posicao = (posicao + 1) % 8; 
        *angulo_atual += angulo_passo;
    }
    else {
        return; 
    }
    
    GPIO_PORTH_AHB_DATA_R = (GPIO_PORTH_AHB_DATA_R & ~0x0F) | meio_passo_H[posicao]; 
    SysTick_Wait1ms(5); 
}
void passo_completo(uint32_t angulo_obj, bool horario, float *angulo_atual)
{
	static int posicao = 0;
    
    uint32_t passos_necessarios = (angulo_obj * 2048) / 360;
    float angulo_passo = 360.0 / 2048.0;

    for (uint32_t i = 0; i < passos_necessarios; i++) {
			if (horario) {
				posicao = (posicao + 1) % 4;
        *angulo_atual += angulo_passo;
       } else {
					posicao = (posicao - 1 + 4) % 4;
					*angulo_atual -= angulo_passo;
        }
			GPIO_PORTH_AHB_DATA_R = (GPIO_PORTH_AHB_DATA_R & ~0x0F) | passo_completo_H[posicao];
			SysTick_Wait1ms(3);
}
}
		
