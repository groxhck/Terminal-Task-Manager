#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include <ctype.h>
#include <unistd.h>

#define MAX_PROCESS 25

typedef struct data_manager
{
    int pid;
    char name[256];
    long memory_status;
}data_manager;
 

// Adicionar os stats da CPU
//
struct  cpu_sets{
	unsigned long long  user;
	unsigned long long  nice;
	unsigned long long  system;
	unsigned long long  idle;
    unsigned long long  iowait;
    unsigned long long  irq;
    unsigned long long  softirq;
};



// Ver os status da CPU
void get_cpu_status(){
    FILE *cpu_file;
    char BUFFER[1024];
    
    // chamando a struct para guardar os dados
    struct cpu_sets cpu;

    cpu_file = fopen("/proc/stat", "r");
    if(cpu_file == NULL){
    	perror("/proc/stat not available"); 
    }
    fgets(BUFFER, sizeof(BUFFER),cpu_file);
    
    sscanf(BUFFER, " cpu %llu %llu %llu %llu %llu %llu %llu ", &cpu.user, 
        &cpu.nice,
         &cpu.system,
          &cpu.idle , 
          &cpu.iowait,
           &cpu.irq, 
           &cpu.softirq); // Inserindo modulos que faltavan iowait irq e softirq  
   
   static unsigned long long previous_total = 0;
   static unsigned long long previous_idle = 0;


   // Aqui vou tentar receber o valores atuais do /proc/stat
   unsigned long long current_total = cpu.user + cpu.nice + cpu.system + cpu.idle + cpu.iowait + cpu.irq + cpu.softirq;

   unsigned long long current_idle = cpu.idle + cpu.iowait;

    unsigned long long delta_total = current_total - previous_total;

    unsigned long long delta_idle = current_idle - previous_idle;

    double cpu_usage = 100.0 * (delta_total - delta_idle ) / delta_total;
    
    printf("CPU USAGE: %.2f%%\n", cpu_usage);
    // 
    previous_total = current_total;
    previous_idle = current_idle;
    fclose(cpu_file);

}
// Ver memoria do sistema
void get_memory_usage(){
    FILE *memory_file;
    // Puxar as memorias Disponiveis, em cache e etc... 
    long mem_total = 0;
    long mem_free  = 0;
    long mem_buf   = 0;
    long mem_chd   = 0; // Memoria cacheada
    long mem_activ = 0;
    long mem_swaptotl = 0;
    long mem_swapfree = 0;
    long mem_swapcach = 0;
    char label[256]; 
    long value;
    char unit[32];


    memory_file = fopen("/proc/meminfo", "r");
   
    if(memory_file == NULL){
    	perror("meminfo dont found");
    }

    while (fscanf(memory_file, "%s %ld %s", label, &value, unit) != EOF){
        if(strcmp(label,"MemTotal:") == 0){
            mem_total = value;
        }
            if(strcmp(label,"MemAvailable:") == 0){
            	mem_free = value;
   	  }
	   if(strcmp(label,"SwapTotal:") == 0){
	   	mem_swaptotl = value;
	   }
	if(strcmp(label, "SwapFree:") == 0){
		mem_swapfree = value;
	}


    }

    long memory_used = mem_total - mem_free;
    long swap_used = mem_swaptotl - mem_swapfree;
    printf("USO RAM: %.2f%%\n",(100.0 * memory_used)/mem_total);
    
 
    printf("RAM USADA: %ld MiB / %ld MB\n", memory_used / 1024, mem_total/1024);


    printf("SWAP USADA: %ld MiB / %ld MiB\n ",swap_used, mem_swaptotl);
    fclose(memory_file);
}




int is_number(const char *str){
    while(*str) {
        if(!isdigit(*str)){
            return 0;
        }
        str++;
    }
    return 1;
}

// Processos do sistema
int compare(const void *a, const void *b){
    const data_manager *p1 = a;
    const data_manager *p2 = b;

    if (p1 -> memory_status > p2->memory_status) return -1;
    if (p1 -> memory_status < p2 -> memory_status) return 1;

    return 0;
}

void list_process(){
    DIR *process_dir;
    struct  dirent *entry;
    int capacity = 32;
    data_manager *processes = malloc(capacity * sizeof(data_manager));
    if(processes == NULL){
        perror("Process Error");
        return;
    }

    int count = 0;
    process_dir = opendir("/proc");
    while((entry = readdir(process_dir)) != NULL){
        if(is_number(entry->d_name)){
            int pid = atoi(entry->d_name);
            char path_process[256];
            sprintf(path_process, "/proc/%d/status", pid);
            FILE *process_file = fopen(path_process, "r");
            if(process_file != NULL){
                char line[256];
                char name[256] = "Unknown";
                long memory = 0;
                while (fgets(line, sizeof(line), process_file)){
                    if(strncmp(line, "Name:", 5)==0){
                        sscanf(line, "Name:\t%s", name);
                    }
                    if(strncmp(line,"VmRSS:",6)==0){
                        sscanf(line,"VmRSS:\t%ld",&memory);
                    }
                }
                if ( count == capacity){
                    capacity *= 2;

                    data_manager *temp = realloc(processes, capacity * sizeof(data_manager));


                    if(temp == NULL){
                        perror("Process capacity rechead");
                        free(processes);
                        fclose(process_file);
                        closedir(process_dir);
                        return;
                    }

                    processes = temp;


                }

                processes[count].pid = pid;
                strcpy(processes[count].name, name);
                processes[count].memory_status = memory;
                count++;

                fclose(process_file);
            
            }
        }
    }

    closedir(process_dir);

    qsort(processes, count, sizeof(data_manager), compare);

    printf("\n%-10s %-30s %-15s\n", "PID", "Process","RAM[MiB]");

    for (int i = 0; i < count && i < MAX_PROCESS; i++){

        printf("%-10d %-30s %-15.2f\n",processes[i].pid,
        processes[i].name,
        processes[i].memory_status / 1024.0);
    }
    free(processes);

}
int main(){
    printf("\033[2J");

    while(1){
        printf("\033[H");
        printf("========================================\n");
        printf("      TERMINAL TASK MANAGER (C)\n");
        printf("========================================\n\n");

        get_cpu_status();
        printf("\n");

        get_memory_usage();
        printf("\n");

        list_process();
        printf("\033[J");
        fflush(stdout);
        sleep(2);
    

    }

    return 0;
}
