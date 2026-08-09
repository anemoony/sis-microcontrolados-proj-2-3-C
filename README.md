# Sistemas Microcontrolados - Laboratórios em C
Laboratórios finais da disciplina de Sistemas Microcontrolados, usando o kit de desenvolvimento EK-TM4C1294-XL e desenvolvimento em
linguagem C. 

## LAB2 - CONTROLE DE POSIÇÃO DO SERVOMOTOR
O projeto foi desenvolvido para controlar a posição de um servo motor usando interfaceamento com teclado matricial e tela LCD.
O teclado é usado para controlar a posição, enquanto o LCD exibe a posição e a duração do pulso PWM. 
### Objetivos:
- Interfacear com LCD 16x2;
- Interfacear com teclado matricial;
- Implementar um timer;
- Interfacear com um motor servo (SG90 ou similar).

## LAB3 - SISTEMA DE POSICIONAMENTO COM MOTOR DE PASSO
Usando protocolo de comunicação UART e terminal (Putty), controlar a posição de um motor de passo 28BYJ-48. O modo terminal é controlado pelo putty,
com o usuário fornecendo um acréscimo ou decréscimo de posição. O modo potenciômetro usa conversão AD, mudando de posição a partir do 
valor lido no potenciômetro da placa auxiliar, configurado em ADC. O modo IDLE faz com que o motor volte para zero graus.

### Objetivo:
- Interfacear com motor de passo:
  - O motor de passo é de responsabilidade de cada equipe (o professor tem alguns motores do modelo 28BYJ-48 para compartilhamento durante a aula. Aproximadamente 2048 passos para passo completo e 4096 para meio passo);
- Interfacear com o conversor AD:
  - Converter no modo potenciômetro configurado em ADC. 
- Interfacear com a interface serial UART com baud rate 19200:
  - Receber dados via terminal (Putty) e enviar, mostrando a posição da rotação objetivo e atual em graus. 
