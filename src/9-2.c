#include <stdio.h>

int main(void) {
	FILE *fin = fopen("fcopy.in", "r");
	FILE *fout = fopen("fcopy.out", "w");

	int ch;
	int prev_space = 0; 

	while ((ch = fgetc(fin)) != EOF) {
		if (ch == ' ' || ch == '\t') {
			if (prev_space==0) {
				fputc(' ', fout);
				prev_space = 1;
			}

		} else {
			fputc(ch, fout);
			prev_space = 0;
		}
	}

	fclose(fin);
	fclose(fout);
	return 0;
}
