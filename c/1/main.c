#include <stdio.h>
#include <string.h>
#include <stdlib.h>

int main() {
  FILE *fp;
  int c;
  fp = fopen("input.txt", "r");

  char line[4] = "";
  int nums[2010] = {0};
  int counts[2010] = {0};

  int i = 0;
  int n = 0;

  while ((c = getc(fp)) != EOF) {
    if (c != '\n') {
      line[i] = c;
      i++;
    } else {
      line[i+1] = '\0';
      int num = strtol(line, NULL, 10);
      i = 0;
      line[0] = '\0';
      n++;

      for (int k = 0; k < 2010; k++) {
        if (nums[k] != num) {
          if (nums[k] == 0) {
            nums[k] = num;
            counts[k] = 1;
            break;
          }
        } else {
          counts[k] = counts[k] + 1;
          break;
        }
      }
    }
  }
  
  int last = n-1;

  for (int j = 0; j < n; j++) {
    if (nums[j] == 0) {
      last = j - 1;
      break;
    }
    for (int m = 0; m < n; m++) {
      int temp_v = nums[m];
      int temp_c = counts[m];
      if (counts[m] < counts[m+1]) {
        counts[m] = counts[m+1];
        nums[m] = nums[m+1];
        nums[m+1] = temp_v;
        counts[m+1] = temp_c;
      }
    }
  }

  int result_hi = nums[0]*nums[1]*nums[2];
  if (result_hi == 99912526) {
    printf("part1: pass\n");
  }

  int result_lo = nums[last]*nums[last-1]*nums[last-2];
  if (result_lo == 544753692) {
    printf("part2: pass\n");
  }

  fclose(fp);
}
