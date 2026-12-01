// student id: 2025201874
// please change the above line to your student id

#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <getopt.h>

void printSummary(int hits, int misses, int evictions)
{
  printf("hits:%d misses:%d evictions:%d\n", hits, misses, evictions);
  FILE *output_fp = fopen(".csim_results", "w");
  assert(output_fp);
  fprintf(output_fp, "%d %d %d\n", hits, misses, evictions);
  fclose(output_fp);
}

void printHelp(const char *name)
{
  printf(
      "Usage: %s [-hv] -s <num> -E <num> -b <num> -t <file>\n"
      "Options:\n"
      "  -h         Print this help message.\n"
      "  -v         Optional verbose flag.\n"
      "  -s <num>   Number of set index bits.\n"
      "  -E <num>   Number of lines per set.\n"
      "  -b <num>   Number of block offset bits.\n"
      "  -t <file>  Trace file.\n\n"
      "Examples:\n"
      "  linux>  %s -s 4 -E 1 -b 4 -t traces/yi.trace\n"
      "  linux>  %s -v -s 8 -E 2 -b 4 -t traces/yi.trace\n",
      name, name, name);
}

typedef struct {
  int valid; //改行有无装东西
  unsigned long long tag; //装的是哪一块
  unsigned long long lru; //最后被用到的时间，越大越新
} Line;

int main(int argc, char *argv[])
{
  int s = -1, E = -1, b = -1, verbose = 0;
  char *tracefile = NULL;
  int opt;
  while((opt = getopt(argc, argv, "hvs:E:b:t:")) != -1){
    switch(opt){
      case 'h': printHelp(argv[0]); return 0;
      case 'v': verbose = 1; break;
      case 's': s = atoi(optarg); break;
      case 'E': E = atoi(optarg); break;
      case 'b': b = atoi(optarg); break;
      case 't': tracefile = optarg; break;
      default: printHelp(argv[0]); return 1;
    }
  }
  if(s < 0 || E <= 0 || b < 0 || tracefile == NULL){
    printHelp(argv[0]);
    return 1;
  }
  int S = 1 << s; //组数=2^s
  Line **cache = malloc((size_t)S * sizeof(Line *));
  assert(cache);
  for(int i = 0;i < S;i++){
    cache[i] = calloc((size_t)E, sizeof(Line));//每组有E行
    assert(cache[i]);
  }
  FILE *fp = fopen(tracefile, "r");
  if(!fp){
    printf("%s: No such file or directory\n", tracefile);
    return 1;
  }
  int hits = 0, misses = 0, evictions = 0;
  unsigned long long clock = 0;
  char op;
  unsigned long long addr;
  int size, reg;
  while(fscanf(fp, " %c %llx,%d %d", &op, &addr, &size, &reg) == 4){
    if(op !='L' && op !='S') continue;
    unsigned long long block = addr >> b;//块号
    unsigned long long set = block &(S -1);//组号 = 块号 mod S
    unsigned long long tag = block >>s;//Tag = 块号/S

    int w = -1;
    for(int i = 0;i<E;i++){
      if(cache[set][i].valid && cache[set][i].tag == tag){
        w = i;
        break;
      }
    }
    if(w >= 0){
      hits++;
      cache[set][w].lru = ++clock;
      if (verbose) printf("%c %llx,%d hit\n", op, addr, size); 
    }
    else {
      misses++;
      w = -1;
      for(int i =0;i<E;i++){
        if(!cache[set][i].valid){
          w = i;
          break;
        }
      }
      if(w < 0){
        evictions++;
        w = 0;
        for(int i = 1; i<E;i++){
          if(cache[set][i].lru < cache[set][w].lru){
            w = i;
          }
        }
      }
      cache[set][w].valid = 1;
      cache[set][w].tag = tag;
      cache[set][w].lru = ++clock;
      if (verbose) printf("%c %llx,%d miss\n", op, addr, size);
    }
  }
  printSummary(hits, misses, evictions);
  fclose(fp);
  for (int i = 0;i < S; i++){
    free(cache[i]);
  }
  free(cache);
  return 0;
}
