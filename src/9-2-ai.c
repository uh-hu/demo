#include <stdio.h>

int main(void) {
	FILE *fin = fopen("fcopy.in", "r");
	if (fin == NULL) return 1;
	FILE *fout = fopen("fcopy.out", "w");
	if (fout == NULL) { fclose(fin); return 1; }

	int ch;
	int prev_space = 0; 

	while ((ch = fgetc(fin)) != EOF) {
		if (ch == ' ' || ch == '\t') {
			if (prev_space==0) {
				fputc(' ', fout);
				prev_space = 1;
			}

		} else if (ch == '\n' || ch == '\r') {

			fputc(ch, fout);
			prev_space = 0;
		} else {
			fputc(ch, fout);
			prev_space = 0;
		}
	}

	fclose(fin);
	fclose(fout);
	return 0;
}
