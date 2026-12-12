# FCD — Filament Change Device

Sistema aberto de troca automática de filamentos para impressoras 3D FDM com firmware [Klipper](https://www.klipper3d.org/).

*An open-source automatic filament changer for Klipper-based FDM 3D printers.*

O FCD foi desenvolvido como Trabalho de Conclusão de Curso em Engenharia de Controle e Automação na Universidade Federal de Ciência e Inovação do Rio de Janeiro (UFCI/RJ, antigo CEFET/RJ), em 2026.

> **Estado do repositório:** por enquanto, apenas o firmware está publicado. As macros do Klipper, os modelos 3D e os arquivos da placa de controle serão adicionados nas próximas atualizações.

## Como funciona

- **Seis módulos de alimentação**, com seletor projetado para até oito filamentos.
- **Apenas três atuadores para todos os módulos:** um motor de passo NEMA 17 traciona um eixo comum a todos os módulos, e um servomotor gira um seletor de excêntricos que engata somente o filamento escolhido. Um segundo servomotor posiciona o módulo de corte.
- **Corte longe do cabeçote:** o filamento é retirado inteiro do cabeçote e tem apenas a ponta deformada cortada, junto ao seletor, fora do tubo PTFE.
- **Buffer** entre o FCD e a impressora, com entrada para filamento externo, que permite usar a impressora normalmente sem desconectar o sistema.
- **Toda a lógica de troca fica no FCD:** a impressora envia comandos simples de texto pela USB e aguarda a confirmação.
- **Menu local** com tela OLED e quatro botões, para calibração, manutenção e registro do material e da cor de cada módulo.

## Hardware de controle

| Componente | Modelo |
|---|---|
| Microcontrolador | Placa compatível com o Raspberry Pi Pico (RP2040, USB-C) |
| Driver do motor de passo | TMC2209, configurado por UART |
| Motor de passo | NEMA 17 (Usongshine 17HS4401) |
| Servomotores | 2 × SPT5425LV, alimentados em 6,6 V |
| Tela | OLED 128 × 64, controlador SSD1306/SSD1315, I2C no endereço 0x3C |
| Indicação | Fita de LEDs WS2812B, um LED por módulo |
| Sensores | 9 chaves mecânicas (6 módulos, convergência, *buffer* e cabeçote) |
| Alimentação | 24 V da impressora; reguladores LM2596 de 5 V e 6,6 V |

### Mapa de pinos

O mapa completo está em [`firmware_FCD/pins.h`](firmware_FCD/pins.h).

| Função | Pinos |
|---|---|
| Driver 1: UART (TX, RX) | GP0, GP1 |
| Driver 1: DIR, STEP, EN | GP2, GP3, GP4 |
| Driver 2: UART (TX, RX) | GP8, GP9 |
| Driver 2: DIR, STEP, EN | GP6, GP7, GP13 |
| Servo do seletor / do cortador | GP14 / GP15 |
| Tela OLED (SDA, SCL) | GP16, GP17 |
| Sensor da convergência | GP18 |
| Sensores dos módulos, do *buffer* e do cabeçote | GP19 a GP22 e GP26 a GP29 |
| Fita de LEDs | GP23 |
| Botões (voltar, confirmar, subir, descer) | GP5, GP10, GP11, GP12 |

## Compilação e gravação do firmware

### 1. Ambiente

1. Instale a [Arduino IDE](https://www.arduino.cc/en/software) (versão 2.x).
2. Em **Arquivo → Preferências → URLs adicionais para Gerenciadores de Placas**, adicione:
   ```
   https://github.com/earlephilhower/arduino-pico/releases/download/global/package_rp2040_index.json
   ```
3. Em **Ferramentas → Placa → Gerenciador de Placas**, instale **Raspberry Pi Pico/RP2040** (Earle F. Philhower, III).

### 2. Bibliotecas

Instale pelo **Gerenciador de Bibliotecas**. O firmware foi testado com estas versões:

| Biblioteca | Versão | Uso |
|---|---|---|
| Núcleo Raspberry Pi Pico/RP2040 (Earle Philhower) | 4.7.1 | Núcleo Arduino para o RP2040; inclui Servo, LittleFS e Wire |
| TMCStepper | 10.1.1 | Configuração do TMC2209 pela UART |
| AccelStepper | 1.64 | Geração dos pulsos de passo, com rampas de aceleração |
| Adafruit SSD1306 | 2.5.15 | Tela OLED |
| Adafruit GFX Library | 1.12.3 | Textos e gráficos da tela |
| Adafruit BusIO | 1.17.14 | Dependência das bibliotecas da Adafruit |
| FastLED | 3.9.20 | Fita de LEDs WS2812B |

### 3. Configuração da placa

Em **Ferramentas**:

- **Placa:** selecione a placa RP2040 correspondente à que você usa (por exemplo, *Raspberry Pi Pico* ou *Generic RP2040*).
- **Flash Size:** escolha uma opção que reserve espaço para o sistema de arquivos (**FS**). O firmware usa o LittleFS para salvar os parâmetros e o estado do sistema, e não funciona corretamente sem essa área.

### 4. Gravação

1. Abra `firmware_FCD/firmware_FCD.ino`. Os demais arquivos da pasta abrem junto, em abas.
2. Na primeira gravação, mantenha pressionado o botão **BOOTSEL** da placa ao conectá-la à USB.
3. Clique em **Carregar**.

Os parâmetros gerais de compilação, como o número de filamentos (`NUM_TOOLS`), de sensores e de LEDs, estão em [`firmware_FCD/config.h`](firmware_FCD/config.h).

## Organização do código

| Arquivo | Conteúdo |
|---|---|
| `firmware_FCD.ino` | Inicialização e laços dos dois núcleos |
| `config.h` | Parâmetros de compilação |
| `pins.h` | Mapa de pinos |
| `variables` | Variáveis globais e valores padrão dos parâmetros ajustáveis |
| `functions` | Movimentação dos atuadores, máquinas de estado, gravação dos parâmetros e configuração do hardware |
| `gcodes` | Interpretação e execução dos comandos recebidos da impressora |
| `interrupts` | Tratamento dos botões |
| `menus` | Telas e navegação do menu |

O núcleo 1 do RP2040 é dedicado à geração dos pulsos do motor de passo, à leitura dos sensores (a cada 10 ms) e ao *homing*. O núcleo 0 cuida dos servos, da comunicação com a impressora, das máquinas de estado, da tela e dos LEDs.

## Protocolo de comandos

O FCD aparece para a impressora como uma porta serial pela USB. Cada comando é uma linha de texto terminada por uma quebra de linha, e o comando seguinte só é processado quando o sistema está livre.

| Comando | Função | Resposta |
|---|---|---|
| `T`*n* | Troca para o módulo *n*; `T-1` apenas descarrega o filamento atual | `ok` ao fim da troca, ou `error:` com a causa |
| `G1 E`*d* `F`*v* | Move o filamento do módulo atual *d* mm, a *v* **mm/s** | `ok` |
| `P1` / `P0` | Informa o início / o fim da impressão | `ok` |
| `FC` | Verifica se ainda há filamento no módulo em uso | `ok` ou `error:RUNOUT` |
| `RFS` | Executa o tratamento de fim de filamento | `ok` ao fim |
| `L`*n* `M`*m* `C`*c* | Carrega o módulo *n*, registrando o material *m* e a cor *c* | — |
| `U`*n* | Descarrega o módulo *n* e remove o seu registro | — |
| `G28 T`*n* `D`*s* | Executa o *homing* do módulo *n* no sentido *s* | — |
| `ST`*n* | Move o seletor para a posição *n* | — |
| `SP`*n* | Move o módulo de corte: `0` normal, `1` expulsão, `2` corte | — |
| `M500` | Salva os parâmetros e o estado na memória flash | — |

Diferentemente do G-code padrão, a velocidade `F` do comando `G1` é dada em **mm/s**. Os comandos podem ser testados em qualquer terminal serial.

## Integração com o Klipper

A integração usa:

- a extensão **G-Code Shell Command**, instalável pelo [KIAUH](https://github.com/dw-0/kiauh), para enviar comandos à porta serial do FCD;
- um *script* em Python (`fcd_sync.py`, com a biblioteca `pyserial`), que envia um comando e aguarda a resposta `ok` antes de liberar a impressora;
- macros no arquivo de configuração do Klipper, que redefinem os comandos de troca `T0` a `T5` gerados pelo fatiador.

As macros e o *script* serão publicados na pasta `klipper/`.

## Calibração

Depois da montagem, os valores que dependem das tolerâncias de cada unidade são ajustados pelo menu do próprio FCD, sem recompilar o firmware:

- passos por milímetro de cada módulo;
- ângulos do servo do seletor e do cortador em cada posição;
- distâncias de corte, de recolhimento, de alimentação e de estacionamento;
- velocidades e corrente, micropassos e modo de operação do driver.

## Licença

Distribuído sob a licença [GNU General Public License v3.0](LICENSE).

## Autor

Felipe Costa de Oliveira Freitas — Engenharia de Controle e Automação, UFCI/RJ (antigo CEFET/RJ).
Orientador: Prof. Thiago Monteiro Tuxi, D.Sc.
