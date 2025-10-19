# Projeto FarmTech: Sistema de Irrigação Inteligente (Fase 2)

Este projeto foi desenvolvido para a disciplina de IoT da FIAP e simula um sistema de irrigação automatizado para a startup fictícia FarmTech Solutions.

## Objetivo

O sistema monitora em tempo real a umidade e o pH do solo, além da presença de nutrientes (NPK), para decidir de forma inteligente quando acionar a irrigação, otimizando o uso da água.

## Como Funciona

O sistema utiliza um microcontrolador ESP32 para ler os dados dos seguintes sensores (simulados na plataforma Wokwi):
* **Umidade do Solo:** Sensor DHT22.
* **pH do Solo:** Sensor de Luz (LDR).
* **Nutrientes (NPK):** Três botões.

A lógica de irrigação foi baseada nas necessidades de uma cultura de tomate (exemplo didático): a irrigação (relé) é acionada **somente se a umidade do solo for inferior a 60% e o pH simulado estiver entre 6.0 e 7.0.**

## Circuito no Wokwi

A imagem abaixo demonstra a montagem do circuito utilizado na simulação:

![Demonstração do Circuito](circuito.png)

## Vídeo de Demonstração

O funcionamento completo do projeto pode ser visualizado no vídeo abaixo:

[Clique aqui para ver o vídeo de demonstração](https://www.youtube.com/watch?v=A7TSfhejf30)