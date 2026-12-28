#include <stdio.h>
#include <string.h>
#include <dirent.h>

struct FileType {
    const char *name;
    unsigned char magic[8];
    int length;
    const char *extension[3]; 
};
  struct FileType known_types[] = {
    {"windows.exe", { 0x4d,0x5A}, 2,{".exe",".dll"}},
    {"zip", { 0x50,0x4B,0x03,0x04}, 4,{".zip"}},
    {"pdf", { 0x25,0x50,0x44,0x46}, 4,{".pdf"}},
    {"png", { 0x89,0x50,0x4E,0x47,0x0D,0x0A,0x1A,0x0A}, 8,{".png"}},
    {"jpg", { 0xFF,0xD8,0xFF}, 3,{".jpg",".jpeg"}},
    {"elf", { 0x7F,0x45,0x4C,0x46}, 4,{".elf",".bin",""}},
};

int main() {

    DIR *target_folder = opendir("."); // open current directory.
    if (target_folder == NULL) {
        printf("Error opening directory\n");
        return 1;
    }

    struct dirent *target_entry; // holds one itme from folder entry.

    while((target_entry = readdir(target_folder)) != NULL) {
       

    unsigned char file_bytes[8] = {0};
    const char *filename = target_entry->d_name;
    FILE *target_file = fopen(filename, "rb");


    if (target_file == NULL ) {
    
        continue;
    } 
    printf("\n---%s---\n", target_entry->d_name);

    int bytes_read = fread(file_bytes,1,8,target_file);

    if (bytes_read == 0) {
        printf("[EMPTY]\n");
        fclose(target_file);

        continue;
    }

   for (int i = 0; i < bytes_read; i++) {
       printf("%02X ", file_bytes[i]);
    }

    printf("\n");
    

   int found_index = -1;
   for (int i = 0; i < sizeof(known_types)/sizeof(known_types[0]); i++) {
       
       
       
       if((bytes_read >= known_types[i].length) && (memcmp(file_bytes, known_types[i].magic, known_types[i].length) == 0 )) {
          
           printf("File type:--- %s---\n", known_types[i].name);
           printf("real extension:---%s---\n", known_types[i].extension[0]);

         found_index = i;
         break; 
       }
       
         
      
   }

    if (found_index == -1) {
           printf("File type:Unknown\n");
       }
 
    const char *claimed_ext = strrchr(filename, '.');
    if (claimed_ext == NULL) {
        claimed_ext = "";
    }
    printf("claimed extension: %s\n", claimed_ext);

    
    if (found_index != -1) {
        int extension_matches = 0; // 1 if any extension matches

        for (int slot = 0; slot < 3; slot++) { // checks each allowed extension slot
            if (known_types[found_index].extension[slot] != NULL &&
                strcmp(claimed_ext, known_types[found_index].extension[slot]) == 0) {
                extension_matches = 1;
                break;
            }
        }

        if (extension_matches == 1) {
            printf("\033[32m[OK]\033[0m\n");
        }else {
            printf("\033[31m[SPOOFED]\033[0m\n");
        }
    }
    

    fclose(target_file);
   
    }
     closedir(target_folder);
    return 0;
}