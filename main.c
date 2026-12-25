#include <stdio.h>


int main() {

    //this is a simple c program in which we are goint to check a files real extension or
    // whether is is hiding soemthing or not
    unsigned char buffer[8] = {0};
    FILE *pfile = fopen("fake.pdf", "rb");


    if (pfile == NULL ) {
        printf("Error opening file\n");
        return 1;
    }

    int count = fread(buffer,1,8,pfile);

   for (int i = 0; i < count; i++) {
       printf("%02X ", buffer[i]);
    }

    printf("\n");
    
    if (count >= 2 && buffer[0] == 0x4d && buffer[1] == 0x5A) {
        printf("windows.exe");
    }
    else if (count >= 4 && buffer[0] == 0x50 && buffer[1] == 0x4B && buffer[2] == 0x03 && buffer[3] == 0x04) {
        printf("zip");
    }
    else if (count >= 4 && buffer[0] == 0x25 && buffer[1] == 0x50 && buffer[2] == 0x44 && buffer[3] == 0x46) {
        printf("pdf");
    }
    else if (count >= 8 && buffer[0] == 0x89 && buffer[1] == 0x50 && buffer[2] == 0x4E && buffer[3] == 0x47 && buffer[4] == 0x0D && buffer[5] == 0x0A && buffer[6] == 0x1A && buffer[7] == 0x0A) {
        printf("png");
    }
    else if (count >= 3 && buffer[0] == 0xFF && buffer[1] == 0xD8 && buffer[2] == 0xFF) {
        printf("jpg");
    }
    else if (count >= 4 && buffer[0] == 0x7F && buffer[1] == 0x45 && buffer[2] == 0x4C && buffer[3] == 0x46) {
        printf("elf");
    }  
    else if (count >= 6 && buffer[0] == 'G' && buffer[1] == 'I' && buffer[2] == 'F' &&
             buffer[3] == '8' && (buffer[4] == '7' || buffer[4] == '9') &&
             buffer[5] == 'a') {
        printf("gif");
    }
    else {
        printf("unknown file type");
    }

    fclose(pfile);

    return 0;
}