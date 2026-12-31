#include <stdio.h>
#include <string.h>
#include <stdlib.h>

int main() {
  FILE *fp;
  int c;
  fp = fopen("input.txt", "r");

  char line[64] = "";
  int nums[2010];

  int i = 0;
  int n = 0;

  while ((c = getc(fp)) != EOF) {
    if (c != '\n') {
      line[i] = c;
      i++;
    } else {
      line[i+1] = '\0';
      nums[n] = strtol(line, NULL, 10);
      i = 0;
      printf("%d\n", nums[n]);
      line[0] = '\0';
      n++;
    }
  }

  fclose(fp);
}
