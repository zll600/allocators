#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <alloca.h>

#define SMALL_SIZE 256
#define MEDIUM_SIZE 1024
#define LARGE_SIZE 1024 * 1024
#define ITERATIONS 100000

void print_separator(const char* title) {
    printf("\n========================================\n");
    printf("%s\n", title);
    printf("========================================\n");
}

void demonstrate_basic_usage(void) {
    print_separator("SECTION 1: Basic Usage & Initialization");

    printf("\n1. malloc - Uninitialized memory:\n");
    int* malloc_arr = malloc(5 * sizeof(int));
    if (malloc_arr == NULL) {
        printf("malloc failed!\n");
        return;
    }
    printf("   Values after malloc: ");
    for (int i = 0; i < 5; i++) {
        printf("%d ", malloc_arr[i]);
    }
    printf("(garbage values)\n");

    for (int i = 0; i < 5; i++) {
        malloc_arr[i] = i * 10;
    }
    printf("   Values after assignment: ");
    for (int i = 0; i < 5; i++) {
        printf("%d ", malloc_arr[i]);
    }
    printf("\n");
    free(malloc_arr);

    printf("\n2. calloc - Zero-initialized memory:\n");
    int* calloc_arr = calloc(5, sizeof(int));
    if (calloc_arr == NULL) {
        printf("calloc failed!\n");
        return;
    }
    printf("   Values after calloc: ");
    for (int i = 0; i < 5; i++) {
        printf("%d ", calloc_arr[i]);
    }
    printf("(all zeros)\n");

    for (int i = 0; i < 5; i++) {
        calloc_arr[i] = i * 20;
    }
    printf("   Values after assignment: ");
    for (int i = 0; i < 5; i++) {
        printf("%d ", calloc_arr[i]);
    }
    printf("\n");
    free(calloc_arr);

    printf("\n3. alloca - Stack allocation (uninitialized):\n");
    int* alloca_arr = alloca(5 * sizeof(int));
    printf("   Values after alloca: ");
    for (int i = 0; i < 5; i++) {
        printf("%d ", alloca_arr[i]);
    }
    printf("(garbage values)\n");

    for (int i = 0; i < 5; i++) {
        alloca_arr[i] = i * 30;
    }
    printf("   Values after assignment: ");
    for (int i = 0; i < 5; i++) {
        printf("%d ", alloca_arr[i]);
    }
    printf("\n");
    printf("   Note: No free() needed for alloca!\n");
}

char* create_with_malloc(void) {
    char* buffer = malloc(100);
    if (buffer) {
        strcpy(buffer, "Data from malloc - survives function return");
    }
    return buffer;
}

char* create_with_alloca_wrong(void) {
    char* buffer = alloca(100);
    strcpy(buffer, "Data from alloca - WILL BE CORRUPTED!");
    return buffer;
}

void demonstrate_memory_lifetime(void) {
    print_separator("SECTION 2: Memory Lifetime");

    printf("\n1. Heap allocation (malloc) - survives function return:\n");
    char* heap_data = create_with_malloc();
    printf("   After function return: %s\n", heap_data);
    free(heap_data);

    printf("\n2. Stack allocation (alloca) - destroyed on function return:\n");
    printf("   WARNING: This would cause undefined behavior!\n");
    printf("   alloca memory is automatically freed when function returns.\n");

    printf("\n3. Demonstrating automatic cleanup with alloca:\n");
    for (int i = 0; i < 3; i++) {
        char* temp = alloca(50);
        sprintf(temp, "Iteration %d - auto cleanup", i);
        printf("   %s\n", temp);
    }
    printf("   All alloca memory from loop automatically cleaned up!\n");
}

void benchmark_allocations(void) {
    print_separator("SECTION 3: Performance Comparison");

    clock_t start, end;
    double cpu_time_used;

    printf("\nAllocating and freeing %d times (size: %d bytes):\n\n", ITERATIONS, SMALL_SIZE);

    start = clock();
    for (int i = 0; i < ITERATIONS; i++) {
        void* ptr = malloc(SMALL_SIZE);
        if (ptr) free(ptr);
    }
    end = clock();
    cpu_time_used = ((double)(end - start)) / CLOCKS_PER_SEC;
    printf("malloc + free:  %.6f seconds\n", cpu_time_used);

    start = clock();
    for (int i = 0; i < ITERATIONS; i++) {
        void* ptr = calloc(1, SMALL_SIZE);
        if (ptr) free(ptr);
    }
    end = clock();
    cpu_time_used = ((double)(end - start)) / CLOCKS_PER_SEC;
    printf("calloc + free:  %.6f seconds (slower due to zeroing)\n", cpu_time_used);

    start = clock();
    for (int i = 0; i < ITERATIONS; i++) {
        void* ptr = alloca(SMALL_SIZE);
        (void)ptr;
    }
    end = clock();
    cpu_time_used = ((double)(end - start)) / CLOCKS_PER_SEC;
    printf("alloca:         %.6f seconds (fastest - no free needed)\n", cpu_time_used);
}

void demonstrate_safety_issues(void) {
    print_separator("SECTION 4: Safety Considerations");

    printf("\n1. Checking malloc/calloc return values:\n");
    size_t huge_size = (size_t)-1;
    void* ptr = malloc(huge_size);
    if (ptr == NULL) {
        printf("   malloc failed for huge size (as expected)\n");
    } else {
        printf("   Unexpectedly succeeded!\n");
        free(ptr);
    }

    printf("\n2. Memory initialization differences:\n");
    struct {
        int id;
        char* name;
        float value;
    } *mal_struct, *cal_struct;

    mal_struct = malloc(sizeof(*mal_struct));
    cal_struct = calloc(1, sizeof(*cal_struct));

    if (mal_struct && cal_struct) {
        printf("   malloc struct - uninitialized:\n");
        printf("     id: %d (garbage)\n", mal_struct->id);
        printf("     name: %p (garbage pointer - dangerous!)\n", (void*)mal_struct->name);

        printf("   calloc struct - zero-initialized:\n");
        printf("     id: %d (0)\n", cal_struct->id);
        printf("     name: %p (NULL - safe)\n", (void*)cal_struct->name);

        free(mal_struct);
        free(cal_struct);
    }

    printf("\n3. Stack size limitations with alloca:\n");
    printf("   Small alloca (1KB): ");
    void* small_stack = alloca(1024);
    (void)small_stack;
    printf("Success\n");

    printf("   WARNING: Large alloca can cause stack overflow!\n");
    printf("   (Not demonstrating to avoid crash)\n");
}

void demonstrate_use_cases(void) {
    print_separator("SECTION 5: Practical Use Cases");

    printf("\n1. Dynamic array with malloc:\n");
    int n = 10;
    int* dynamic_array = malloc(n * sizeof(int));
    if (dynamic_array) {
        for (int i = 0; i < n; i++) {
            dynamic_array[i] = i * i;
        }
        printf("   Squares: ");
        for (int i = 0; i < n; i++) {
            printf("%d ", dynamic_array[i]);
        }
        printf("\n");
        free(dynamic_array);
    }

    printf("\n2. Temporary buffer with alloca:\n");
    char* temp_buffer = alloca(256);
    sprintf(temp_buffer, "PID: %d, Time: %ld", 12345, time(NULL));
    printf("   Formatted string: %s\n", temp_buffer);
    printf("   (automatically freed when function returns)\n");

    printf("\n3. Zero-initialized matrix with calloc:\n");
    int rows = 3, cols = 4;
    int (*matrix)[cols] = calloc(rows, sizeof(*matrix));
    if (matrix) {
        printf("   3x4 matrix (all zeros by default):\n");
        for (int i = 0; i < rows; i++) {
            printf("   ");
            for (int j = 0; j < cols; j++) {
                printf("%d ", matrix[i][j]);
            }
            printf("\n");
        }
        free(matrix);
    }
}

void print_summary(void) {
    print_separator("SUMMARY: When to Use Each Function");

    printf("\nUse malloc when:\n");
    printf("  - Memory needs to persist beyond function scope\n");
    printf("  - Allocating large amounts of memory\n");
    printf("  - Need explicit control over memory lifetime\n");
    printf("  - Portability is important\n");

    printf("\nUse calloc when:\n");
    printf("  - Need zero-initialized memory\n");
    printf("  - Allocating arrays\n");
    printf("  - Want to avoid uninitialized pointer bugs\n");
    printf("  - Need overflow protection in size calculation\n");

    printf("\nUse alloca when:\n");
    printf("  - Memory only needed within function\n");
    printf("  - Size is small (< few KB)\n");
    printf("  - Performance is critical\n");
    printf("  - Can guarantee no stack overflow\n");

    printf("\nGolden Rules:\n");
    printf("  1. ALWAYS check malloc/calloc return for NULL\n");
    printf("  2. ALWAYS free() heap memory when done\n");
    printf("  3. NEVER return pointers to alloca memory\n");
    printf("  4. NEVER use alloca with user-controlled sizes\n");
    printf("  5. When in doubt, use malloc/calloc for safety\n");
}

int main(void) {
    printf("MEMORY ALLOCATION DEMONSTRATION\n");
    printf("Comparing malloc vs calloc vs alloca\n");

    demonstrate_basic_usage();
    demonstrate_memory_lifetime();
    benchmark_allocations();
    demonstrate_safety_issues();
    demonstrate_use_cases();
    print_summary();

    printf("\n========================================\n");
    printf("Demo completed successfully!\n");
    printf("========================================\n");

    return 0;
}
