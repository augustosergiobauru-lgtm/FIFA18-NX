#include <switch.h>
#include <stdio.h>
#include <stdint.h>
uint32_t add32(uint32_t,uint32_t);
uint32_t sub32(uint32_t,uint32_t);
uint32_t xor32(uint32_t,uint32_t);
uint32_t and32(uint32_t,uint32_t);
uint32_t or32(uint32_t,uint32_t);
uint32_t mul32(uint32_t,uint32_t);
uint32_t read_be32(const uint8_t *);
int main(void){
 consoleInit(NULL);
 padConfigureInput(1,HidNpadStyleSet_NpadStandard);
 PadState pad; padInitializeDefault(&pad);
 const uint8_t bytes[]={0x12,0x34,0x56,0x78};
 int ok=0;
 #define CHECK(label,expr) do {int pass=(expr); ok+=pass; printf("%s: %s\n",label,pass?"OK":"FAIL");}while(0)
 puts("FIFA18-NX | Laboratorio independente ARM64\nSem arquivos do jogo\n");
 CHECK("add32",add32(0xffffffffu,2)==1);
 CHECK("sub32",sub32(0,1)==0xffffffffu);
 CHECK("xor32",xor32(0x55,0xff)==0xaa);
 CHECK("and32",and32(0x55,0x0f)==5);
 CHECK("or32",or32(0x55,0x0f)==0x5f);
 CHECK("mul32",mul32(0xffffffffu,2)==0xfffffffeu);
 CHECK("read_be32",read_be32(bytes)==0x12345678u);
 printf("\n%d/7 OK. + para sair.\n",ok);
 while(appletMainLoop()){padUpdate(&pad);if(padGetButtonsDown(&pad)&HidNpadButton_Plus)break;consoleUpdate(NULL);}
 consoleExit(NULL);return 0;
}
