#include <stdio.h>
#include <stdlib.h>

void bubble_sort(int[], int, FILE *);

int main(int argc, char *argv[]) {
    if (argc < 3) {
        printf("Please enter the input file or output file!\n");
        return 1;
    }

    FILE *fin = fopen(argv[1], "r");
    FILE *fout = fopen(argv[2], "w");

    if (fin == NULL || fout == NULL) {
        printf("Error: Could not open files.\n");
        return 1;
    }

    int data[100];
    int n;

    if (fscanf(fin, "%d", &n) != 1) {
        fclose(fin); fclose(fout);
        return 1;
    }

    for (int i = 0; i < n; i++) {
        fscanf(fin, "%d", &data[i]);
    }

    bubble_sort(data, n, fout);

    fprintf(fout, "Sorted: ");
    for (int i = 0; i < n; i++) {
        fprintf(fout, "%d ", data[i]);
    }
    fprintf(fout, "\n");

    fclose(fin);
    fclose(fout);

    return 0;
}

void bubble_sort(int arr[], int n, FILE *fout) {
    // Todo: implement bubble sort algorithm
	for (int j = 0 ; j<n-1; j++) {
		int a = 0;
	
		for (int i = 0; i<n-1-j; i++) {
			if ( arr[i]>arr[i+1]) {
				int t = arr[i];
				arr[i] = arr[i+1];
				arr[i+1] = t;
				a = 1;
			}
		}

		if(a==0 && j!=0)
			break;

		fprintf(fout,"Pass %d: ",j+1);     
		for(int h =0; h<n; h++)
 			fprintf(fout, "%d ",arr[h]);
        fprintf(fout,"\n");
		
	}
	
}
