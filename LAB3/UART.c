// UART.c
// Desenvolvido para a placa EK-TM4C1294XL
// Inicializa as portas J e N
// Prof. Guilherme Peron


#include <stdint.h>

#include "tm4c1294ncpdt.h"

  
#define GPIO_PORTA  (0x0001) //bit 0

// -------------------------------------------------------------------------------
// Função GPIO_Init
// Inicializa o port A para habilitar a UART
// Parâmetro de entrada: Não tem
// Parâmetro de saída: Não tem
void GPIO_Init(void)
{
	//1a. Ativar o clock para a porta setando o bit correspondente no registrador RCGCUART
	SYSCTL_RCGCUART_R |= 0x0001;
	//1b. Após isso verificar no PRUART se a porta está pronta para uso.
  while((SYSCTL_PRUART_R & (0x0001) ) != (0x0001) ){};
	
	//7a. Ativar o clock para a porta setando o bit correspondente no registrador RCGCUART
	SYSCTL_RCGCGPIO_R |= (GPIO_PORTA);
	//7b. Após isso verificar no PRGPIO se a porta está pronta para uso.
  while((SYSCTL_PRGPIO_R & (GPIO_PORTA) ) != (GPIO_PORTA) ){};
		
	// 2. Limpar o bit UARTEN de UARTCTL
	UART0_CTL_R = 0x0000;
		
	// 3. Escrever o baudrate nos registradores
	UART0_IBRD_R = 260;
	UART0_FBRD_R = 27;

	// 4. Escolher paridade, stop bits, tamanho da palavra e fila
	UART0_LCRH_R = 0x007A;  //Paridade impar, 8bits, 2 stop bits e FIFO habilitada
		
	// 5. Limpar os bits para que seja usado o clock do sistema
	UART0_CC_R = 0x00;
		
	//GPIO
	
	//8. Desabilitar a funcionalidade analógica no registrador GPIOAMSEL.
	GPIO_PORTA_AHB_AMSEL_R = 0x00;
	
	//9. Escolher a função alternativa dos pinos respectivos TX e RX no registrador GPIOPCTL
	GPIO_PORTA_AHB_PCTL_R = 0x11;
		
	//10. Habilitar os bits de função alternativa no registrador GPIOAFSEL nos pinos respectivos à UART.
	GPIO_PORTA_AHB_AFSEL_R = 0x03;
		
	//11.Configurar os pinos como digitais no registrador GPIODEN
	GPIO_PORTA_AHB_DEN_R = 0x03;
	
		// 6. Habilitar as flags RXE, TXE e UARTEN no registrador UARTCTL (habilitar a recepção, transmissão e a UART)
	UART0_CTL_R = 0x0301; //0011 0000 0001
	
}	

// -------------------------------------------------------------------------------
// Função de recepção
	char Recepcao_UART(void) 
{
    // FIFO Empty
    while((UART0_FR_R & 0x10) == 0x10) {} 
    
		char data = UART0_DR_R & 0xFF;
    // Quando for 0, o conteudo de UARTDR é uma variável de 8 bits
    return (data); 
}
	
	//Função de transmissão
	void Transmissao_UART(unsigned char data) {
  //FIFO FULL  
		while ((UART0_FR_R & 0x20) != 0) {} // Espera bit TXFF
			UART0_DR_R = data;
}


