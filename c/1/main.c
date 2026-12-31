#include <stdio.h>
#include <string.h>
#include <stdlib.h>

int main() {
  FILE *fp;
  int c;

  // open file for reading
  fp = fopen("input.txt", "r");

  // i know that every line is 3 chars, so we make a container
  // of len 3 plus 1 for the terminator
  char line[4] = "";

  // i know there are 2010 lines in the input, so I can pre-allocate
  // the goal is to store nums in one list and counts per num in another
  int nums[2010] = {0};
  int counts[2010] = {0};

  int i = 0;
  int n = 0;

  // read 1 char at a time until end of file
  while ((c = getc(fp)) != EOF) {
    // if char is not a new line, we insert it into the line continer
    if (c != '\n') {
      line[i] = c;
      i++;
    } else {
      // if char is a new line, we know we have a complete number,
      // so we add terminator and covert to int using strtol
      // i forgot why we need the terminator... to signal the string is complete?
      line[i+1] = '\0';
      int num = strtol(line, NULL, 10);
      i = 0;
      line[0] = '\0'; // this clears the line container
      n++;

      // once we have the number on the line,
      // we iterate through the nums array...
      for (int k = 0; k < 2010; k++) {
        // if we don't see the number in the array
        if (nums[k] != num) {
          // we insert the number once we get to the first vacant slot
          if (nums[k] == 0) {
            nums[k] = num;
            counts[k] = 1;
            break;
          }
        } else {
          // if num already is in the array, we increment its count
          counts[k] = counts[k] + 1;
          break;
        }
      }
    }
  }
  
  int last = n-1;

  // bubble sort nums by their count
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

  // mult the top 3 numbers by count for part 1,
  // this won't work if have more than 3 ties...
  int result_hi = nums[0]*nums[1]*nums[2];
  if (result_hi == 99912526) {
    printf("part1: pass\n");
  }

  // mult bottom 3 by count for part 2
  int result_lo = nums[last]*nums[last-1]*nums[last-2];
  if (result_lo == 544753692) {
    printf("part2: pass\n");
  }

  fclose(fp);
}
