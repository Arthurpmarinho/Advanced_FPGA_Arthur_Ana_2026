# Laboratório de FPGA Avançado

> Tradução para português do Brasil do material original em francês do repositório [lfiack/ENSEA_2A_FPGA_Public](https://github.com/lfiack/ENSEA_2A_FPGA_Public/tree/main/majeure/3-tp). Licença no arquivo [LICENSE](LICENSE).

## Tutorial Nios V

### Organização

Um projeto que usa um soft-processador pode se tornar muito complexo rapidamente. É importante manter uma hierarquia clara.

1. Crie uma pasta para este laboratório (ex.: ```tp_nios_v```).

2. Dentro dessa pasta, crie as seguintes subpastas:
    * ```rtl```: contém os códigos VHDL e Verilog,
    * ```synt```: o projeto Quartus para a síntese,
    * ```sim```: os arquivos de simulação do Modelsim,
    * ```sopc```: a configuração do soft-processador,
    * ```soft```: o código C executado pelo soft-processador.

### Criação do projeto

1. Na pasta ```synt```, crie dois arquivos:
    * ```tp_nios_v.qpf```
    * ```tp_nios_v.qsf```

2. No arquivo ```tp_nios_v.qpf```, adicione as duas linhas a seguir:
```tcl
QUARTUS_VERSION = "24.1"
PROJECT_REVISION = "tp_nios_v"
```

3. No arquivo ```tp_nios_v.qsf```, adicione as seguintes linhas:

```tcl
set_global_assignment -name FAMILY "Cyclone V"
set_global_assignment -name DEVICE 5CSEBA6U23I7
set_global_assignment -name TOP_LEVEL_ENTITY "tp_nios_v"
set_global_assignment -name PROJECT_OUTPUT_DIRECTORY output_files
set_instance_assignment -name PARTITION_HIERARCHY root_partition -to | -section_id Top

set_global_assignment -name VHDL_FILE ../rtl/tp_nios_v.vhd
```

4. Na pasta ```rtl```, crie um arquivo ```tp_nios_v.vhd```

```vhdl
library ieee;
use ieee.std_logic_1164.all;

entity tp_nios_v is
    port (
        i_clk : in std_logic;
        i_rst_n : in std_logic;

        o_led : out std_logic_vector(9 downto 0)
    );
end entity tp_nios_v;

architecture rtl of tp_nios_v is
    
begin
    
end architecture rtl;
```

5. Você já pode adicionar as restrições (constraints) diretamente no arquivo ```tp_nios_v.qsf```:

```tcl
set_location_assignment PIN_V11 -to i_clk
set_location_assignment PIN_AH17 -to i_rst_n
set_location_assignment PIN_AG28 -to o_led[0]
set_location_assignment PIN_AE25 -to o_led[1]
set_location_assignment PIN_AG26 -to o_led[2]
set_location_assignment PIN_AG25 -to o_led[3]
set_location_assignment PIN_AG23 -to o_led[4]
set_location_assignment PIN_AH21 -to o_led[5]
set_location_assignment PIN_AF22 -to o_led[6]
set_location_assignment PIN_AG20 -to o_led[7]
set_location_assignment PIN_AG18 -to o_led[8]
set_location_assignment PIN_AG15 -to o_led[9]

set_instance_assignment -name IO_STANDARD "3.3-V LVTTL" -to i_clk
set_instance_assignment -name IO_STANDARD "3.3-V LVTTL" -to i_rst_n
set_instance_assignment -name IO_STANDARD "3.3-V LVTTL" -to o_led[0]
set_instance_assignment -name IO_STANDARD "3.3-V LVTTL" -to o_led[1]
set_instance_assignment -name IO_STANDARD "3.3-V LVTTL" -to o_led[2]
set_instance_assignment -name IO_STANDARD "3.3-V LVTTL" -to o_led[3]
set_instance_assignment -name IO_STANDARD "3.3-V LVTTL" -to o_led[4]
set_instance_assignment -name IO_STANDARD "3.3-V LVTTL" -to o_led[5]
set_instance_assignment -name IO_STANDARD "3.3-V LVTTL" -to o_led[6]
set_instance_assignment -name IO_STANDARD "3.3-V LVTTL" -to o_led[7]
set_instance_assignment -name IO_STANDARD "3.3-V LVTTL" -to o_led[8]
set_instance_assignment -name IO_STANDARD "3.3-V LVTTL" -to o_led[9]
```

6. Abra o projeto (```tp_nios_v.qpf```) no Quartus.

### Criação do SOPC

1. Abra o ```Platform Designer```

> Tools > Platform Designer

Essa ferramenta permite construir o seu próprio microcontrolador (uhul!)

2. Salve na pasta ```sopc```. Chame-o de ```nios.qsys```

3. O clock já está presente; adicione o processador

> Processors and Peripherals > Embedded Processors > Nios V/m Microcontroller Intel FPGA IP

4. Nas opções do processador, ative a opção ```Enable Reset from Debug Module```

5. Adicione uma memória _On-Chip_. Configure ```Total memory size``` para ```131072```

> Basic Functions > On Chip Memory > On-Chip Memory (RAM or ROM) Intel FPGA IP

6. Adicione o módulo JTAG UART.

> Interface Protocols > JTAG UART Intel FPGA IP

7. Adicione um PIO. Configure ```Width``` para ```10```

> Processors and Peripherals > Peripherals > PIO (Parallel I/O) Intel FPGA IP

8. Exporte ```external_connection```

![pio](figures/pio.png)

9. Conecte o clock a todos os componentes como na figura a seguir:

![clock](figures/clock.png)

10. Conecte os sinais ```clk_reset``` e ```dbg_reset_out``` conforme a figura a seguir:

![reset](figures/reset.png)

11. Conecte o sinal ```instruction_manager``` do processador ao sinal ```s1``` da memória:

![instruction_manager](figures/instruction_manager.png)

12. Conecte o sinal ```data_manager``` aos demais componentes:

![data_manager](figures/data_manager.png)

13. Gere os endereços.

> System > Assign Base Addresses

14. Configure o vetor de reset:

> Dê um duplo clique no processador ```intel_niosv_m_0```
> Na seção ```Traps, Exceptions and Interrupts```, configure ```Reset Agent``` para ```on_chip_memory2_0.s1```

![rest_agent](figures/reset_agent.png)

15. Salve.

16. Gere o código HDL e feche o Platform Designer.

> Clique em Generate HDL. Escolha VHDL em vez de Verilog. Deixe os demais parâmetros com os valores padrão.

### De volta ao Quartus

1. Adicione o arquivo ```sopc/nios/synthesis/nios.qip``` ao projeto, como sugerido pelo software.

2. Abra o arquivo ```tp_nios_v.vhd``` e, antes da declaração da ```entity```, adicione as duas linhas a seguir:

```vhdl
library nios;
use nios.nios;
```

3. Instancie o soft-processador:

```vhdl
nios0 : entity nios.nios
    port map (
        clk_clk                          => i_clk,
        reset_reset_n                    => i_rst_n,
        pio_0_external_connection_export => o_led
    );
```

> Os nomes dos sinais podem ser copiados e colados do arquivo ```sopc/nios/nios_inst.vhd```

4. Compile o projeto e programe a placa, como de costume. Se você não encontrar o arquivo para gravar o seu FPGA, é possível que estejam faltando arquivos de licença; siga [o tutorial](get_licence.md) para criar e importar a sua licença.

### Criação do projeto de software

1. Na pasta ```soft```, crie uma pasta ```app```

2. Nessa pasta ```app```, crie um arquivo ```main.c```

3. Abra a ferramenta ```niosv-shell```. É um terminal pouco amigável.

4. Com o comando ```cd```, navegue até a sua pasta de trabalho (```tp_nios_v```).

5. Crie o BSP:

> niosv-bsp -c -t=hal --sopc-info=sopc/nios.sopcinfo soft/bsp/settings.bsp

6. Crie o projeto da aplicação:

> niosv-app -a=soft/app/ -b=soft/bsp/ -s=soft/app/main.c

7. Abra a IDE a partir do terminal ```niosv-shell```:

> RiscFree

8. Uma janela pede para você escolher um _workspace_. Escolha a pasta ```soft```.

9. Importe o ```bsp```

> File > Import Nios V CMake project...

10. Importe o ```app```

> File > Import Nios V CMake project...

### Hello, world!

1. Abra o arquivo ```main.c``` e adicione este código simples:

```C
#include <stdio.h>

int main (void)
{
	printf("Hello, world!\n");

	return 0;
}
```

2. Compile o projeto

3. Execute o programa:

> Run > Run 

Escolha

> Ashling RISC-V Hardware Debugging

Depois

> app.elf

Na aba ```Debugger```

> Clique em Auto-detect Scan Chain

Depois escolha 

> 5CSEBA6

![debugger](figures/debugger.png)

Por fim, clique em ```Run```.

4. O soft-processador agora está programado. Desconecte o debugger (veja a imagem abaixo)

![stop](figures/stop.png)

5. No terminal, conecte-se ao soft-processador 

> juart-terminal

Você deve ver o conteúdo do seu printf aparecer!

### O inevitável pisca-pisca sequencial (chenillard)

Pois é, você achou que ia escapar? Pois não.

As macros para acessar o PIO estão disponíveis no seguinte arquivo:

> ```bsp/drivers/inc/altera_avalon_pio_regs.h```

A macro que nos interessa é:

> ```IOWR_ALTERA_AVALON_PIO_DATA(base, data)```

onde ```base``` é o endereço do PIO conforme definido no soft-processador.

O endereço, por sua vez, é definido em ```bsp/system.h``` com o nome ```PIO_0_BASE```.

Por fim, você precisará de um atraso; use ```usleep(useconds_t usec)```.

Não esqueça os includes:
```C
#include <unistd.h> // for usleep

#include "system.h"
#include "altera_avalon_pio_regs.h"
```

1. Escreva um chenillard (LEDs acendendo em sequência).

## Pequeno projeto

Numa tela mágica de verdade (Etch A Sketch), a tela não é apagada apertando um botão, e sim virando a tela de cabeça para baixo.
A placa usada no laboratório tem um acelerômetro. Você vai usá-lo como sinal para apagar a tela.

O acelerômetro usado é o ADXL345, da Analog Devices, cuja documentação está disponível aqui: [adxl345.pdf](https://www.analog.com/media/en/technical-documentation/data-sheets/adxl345.pdf).

### O nível de bolha

Você vai começar com algo mais simples. Quando se tem um martelo, todo problema parece um prego.
E quando se tem um acelerômetro e LEDs, faz-se um nível de bolha. Pode ser útil para instalar uma prateleira.

Para esta parte, você pode simplesmente partir do laboratório do chenillard.
O objetivo deste projeto é exibir o ângulo da placa nos LEDs, ao estilo de um nível de bolha.

As etapas a seguir estão aqui para ajudar você a se organizar. Lembre-se de consultar o [Anexo](#anexo), em especial as partes sobre o [Controlador I2C](#controlador-i2c) e o [Acelerômetro ADXL345](#acelerômetro-adxl345).

1. Edite o soft-processador para adicionar um controlador I2C.
2. Modifique o VHDL de acordo.
3. Apague a pasta ```bsp``` e todos os arquivos (exceto ```main.c```) da pasta ```app```.
4. Recrie o bsp e o app e importe-os no RiscFree.
    * O chenillard ainda deve funcionar!
5. Escreva o código que representa o ângulo da placa nos LEDs ao estilo de um nível de bolha.

### O retorno da tela mágica

1. Integre o projeto da tela mágica (Etch A Sketch) da minor ao seu projeto.
2. Adicione um PIO ao seu soft-processador. Ele servirá como sinal de apagamento da tela mágica.
3. Não esqueça de apagar e recriar o bsp e o app.
4. Escreva o código que apaga a tela quando a placa é virada, como numa tela mágica de verdade.

# Anexo

## Controlador I2C

No ```Platform Designer```: 

> Interface Protocols > Serial > Avalon I2C (Master) Intel FPGA IP

![i2c_master](figures/i2c_master.png)

No ```vhdl```:

```vhdl
nios0 : entity nios.nios
    port map (
        -- ...
        i2c_0_i2c_serial_sda_in => s_i2c_sda_in,
        i2c_0_i2c_serial_scl_in => s_i2c_scl_in,
        i2c_0_i2c_serial_sda_oe => s_i2c_sda_oe,
        i2c_0_i2c_serial_scl_oe => s_i2c_scl_oe
    );
    
s_i2c_scl_in <= io_i2c_scl;
io_i2c_scl <= '0' when s_i2c_scl_oe = '1' else 'Z';

s_i2c_sda_in <= io_i2c_sda;
io_i2c_sda <= '0' when s_i2c_sda_oe = '1' else 'Z';

o_i2c_ncs <= '1';
o_i2c_sdo <= '0';
```

No programa em ```C```:

```C
#include "altera_avalon_i2c.h"
```

Para exemplos de código: [Embedded Peripherals IP User Guide](ug-683130-852098.pdf)
Ou aqui: [fpga-i2c-host-core](https://www.intel.com/content/www/us/en/docs/programmable/683130/25-1/fpga-i2c-host-core.html)

Lista de funções úteis:
```C
ALT_AVALON_I2C_DEV_t* alt_avalon_i2c_open(const char* name);
```
```C
void alt_avalon_i2c_master_target_set(ALT_AVALON_I2C_DEV_t * i2c_dev, alt_u32 target_addr);
```
```C
ALT_AVALON_I2C_STATUS_CODE alt_avalon_i2c_master_tx_rx(ALT_AVALON_I2C_DEV_t *i2c_dev,
                                       const alt_u8 * txbuffer,
                                       const alt_u32 txsize,
                                       alt_u8 * rxbuffer,
                                       const alt_u32 rxsize,
                                       const alt_u8 use_interrupts);
```
```C
ALT_AVALON_I2C_STATUS_CODE alt_avalon_i2c_master_tx(ALT_AVALON_I2C_DEV_t *i2c_dev,
                                       const alt_u8 * buffer,
                                       const alt_u32 size,
                                       const alt_u8 use_interrupts);
```

## Acelerômetro ADXL345

1. Para testar a conexão I2C, você pode ler o registrador ```DEVID``` (endereço ```0x00```).
    * O valor retornado deve ser sempre ```0xE5```
2. Para iniciar o acelerômetro, basta escrever '1' no bit ```Measure``` do registrador ```POWER_CTL```, cujo endereço é ```0x2D```.
3. Em seguida, você pode ler os 6 registradores de ```DATAX0``` a ```DATAZ1``` em uma única leitura.
```C
uint8_t rxbuffer[6];
...
alt_avalon_i2c_master_tx_rx(i2c_dev, txbuffer, 1, rxbuffer, 6, ALT_AVALON_I2C_NO_INTERRUPTS);
```
4. A formatação dos resultados pode ser um pouco _chata_; esse não é o objetivo de hoje, então aqui está o código:
```C
int16_t x, y, z;
x = (rxbuffer[1] << 8) + rxbuffer[0];
y = (rxbuffer[3] << 8) + rxbuffer[2];
z = (rxbuffer[5] << 8) + rxbuffer[4];
```

## Restrições da placa TELECRAN

J2 corresponde ao GPIO0
J1 corresponde ao GPIO1

### LEDs
| Nome | GPIO  | FPGA |
| :--- |:-----:| ----:|
| LED0 | J1:5  | AG28 |
| LED1 | J1:7  | AE25 |
| LED2 | J1:9  | AG26 |
| LED3 | J1:13 | AG25 |
| LED4 | J1:17 | AG23 |
| LED5 | J1:21 | AH21 |
| LED6 | J1:25 | AF22 |
| LED7 | J1:27 | AG20 |
| LED8 | J1:33 | AG18 |
| LED9 | J1:37 | AG15 |

### Encoders
| Nome     | GPIO  | FPGA |
| :------- |:-----:| ----:|
| LEFT_PB  | J1:10 | AH27 |
| LEFT_A   | J1:8  | AF27 |
| LEFT_B   | J1:6  | AF28 |
| RIGHT_PB | J2:40 | AA11 |
| RIGHT_A  | J2:38 | AA26 |
| RIGHT_B  | J2:39 | AA13 |

### ADXL345
| Nome | GPIO  | FPGA |
| :--- |:-----:| ----:|
| INT1 | J2:33 | Y18  |
| INT2 | J2:34 | Y17  |
| nCS  | J2:32 | W14  |
| SCL  | J2:37 | Y11  |
| SDA  | J2:36 | AB26 |
| SDO  | J2:35 | AB25 |
