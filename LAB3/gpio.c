// gpio.c
// Desenvolvido para a placa EK-TM4C1294XL


#include <stdint.h>

#include "tm4c1294ncpdt.h"

#define GPIO_PORTM  (0x0800) //bit 11
#define GPIO_PORTL  (0x0400) //bit 10

void GPIO_Init(void)
{
	//1a. Ativar o clock para a porta setando o bit correspondente no registrador RCGCGPIO
	SYSCTL_RCGCGPIO_R = (GPIO_PORTM | GPIO_PORTL);
	//1b.   após isso verificar no PRGPIO se a porta está pronta para uso.
  while((SYSCTL_PRGPIO_R & (GPIO_PORTM | GPIO_PORTL) ) != (GPIO_PORTM | GPIO_PORTL) ){};
	
	// 2. Limpar o AMSEL para desabilitar a analógica
	GPIO_PORTM_AMSEL_R = 0x00;
	GPIO_PORTL_AMSEL_R = 0x00;
		
	// 3. Limpar PCTL para selecionar o GPIO
	GPIO_PORTM_PCTL_R = 0x00;
	GPIO_PORTL_PCTL_R = 0x00;

	// 4. DIR para 0 se for entrada, 1 se for saída
		// Configurar todos como entrada pela questão da alta impedancia
	GPIO_PORTM_DIR_R = 0x00;					//1111 0000
	GPIO_PORTL_DIR_R = 0x00; 					//0000 1111
		
	// 5. Limpar os bits AFSEL para 0 para selecionar GPIO sem função alternativa	
	GPIO_PORTM_AFSEL_R = 0x00;
	GPIO_PORTL_AFSEL_R = 0x00; 
		
	// 6. Setar os bits de DEN para habilitar I/O digital	
	GPIO_PORTM_DEN_R = 0xF0;   			//PM4-7
	GPIO_PORTL_DEN_R = 0x0F; 		   	//PL0-3
	
	// 7. Habilitar resistor de pull-up interno, setar PUR para 1
	
	GPIO_PORTM_PUR_R = 0xF0;   //PM4-7	
	GPIO_PORTL_PUR_R = 0x0F;   //PL0-3	
}
