#include "da-big-one.c"
#include <assert.h>
#include <err.h>
#include <errno.h>
#include <locale.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define TABLE_SIZE 1024

struct pair {
    int key;
    int value;
};

typedef struct hashmap {
    struct pair *list;
    int size;
} Hashmap;

struct hashmap *InitMap() {
    struct hashmap *temp;
    temp = calloc(TABLE_SIZE, sizeof(struct hashmap));
    // memset(temp, -1, TABLE_SIZE * (sizeof(struct hashmap) / sizeof(char)));
    return temp;
}

static inline int GetSign(int num) { return num >> 31 | 1; }

int Get(struct hashmap *map, int key) {
    int real_key = (key % TABLE_SIZE) * GetSign(key);
    if (map[real_key].size == 0) return -1;

    for (int i = 0; i < map[real_key].size; i++) {
        if (map[real_key].list[i].key == key)
            return map[real_key].list[i].value;
    }
    return -1;
}

int Put(struct hashmap *map, int key, int value) {
    int real_key = (key % TABLE_SIZE) * GetSign(key);
    // int ret      = -1;
    // if ((ret = Get(map, key) != -1)) return ret;
    if (!map[real_key].list) {
        map[real_key].list = calloc(10, sizeof(struct pair));
        map[real_key].size = 0;
    }
    map[real_key].list[map[real_key].size] =
        (struct pair){ .key = key, .value = value };
    map[real_key].size++;
    return 0;
}

int *TwoSumHash(int *nums, int numsSize, int target, int *returnSize) {
    Hashmap *map  = InitMap();
    int cur       = 0;
    int match     = -1;
    int *ret_pair = malloc(2 * sizeof(int));
    ret_pair[0]   = -1;
    ret_pair[1]   = -1;
    *returnSize   = 2;
    for (int i = 0; i < numsSize; i++) {
        cur   = nums[i];
        match = Get(map, target - cur);
        if (match != -1 && match != i) {
            ret_pair[0] = match;
            ret_pair[1] = i;
            break;
        }
        Put(map, cur, i);
    }

    free(map);
    return ret_pair;
}

int GetSignf(float f) {
    int *ptr = (int *)(void *)&f;
    return *ptr >> 31 | 1;
}

int GetHash(int num) { return (num % 1'000'000) * (num >> 31 | 1); }

long GetTimeNS() {
    struct timespec time;
    clock_gettime(CLOCK_REALTIME, &time);
    return time.tv_sec * 1'000'000'000 + time.tv_nsec;
}

int *AnotherSum(int *nums, int numsSize, int target, int *returnSize) {
    int min_val  = 0;
    int max_val  = 0;
    int *min_ptr = 0, *max_ptr = 0;
    int *ans    = calloc(2, sizeof(int));
    *returnSize = 2;
    for (int i = 0; i < numsSize; i++) {
        max_val = nums[i] > max_val ? nums[i] : max_val;
        min_val = nums[i] < min_val ? nums[i] : min_val;
    }
    if (max_val > 0) {
        max_ptr = (int *)malloc((1 + max_val) * sizeof(int));
        for (int i = 0; i <= max_val; i++)
            max_ptr[i] = -1;
        // memset(max_ptr, 255, sizeof(int) * (max_val + 1));
    }
    if (min_val < 0) {
        min_ptr = (int *)malloc(-(-1 + min_val) * sizeof(int));
        for (int i = 0; i <= -min_val; i++)
            min_ptr[i] = -1;
        // memset(min_ptr, -1, sizeof(int) * -min_val + 1);
    }

    int check  = -1;
    int result = 0;
    for (int i = 0; i < numsSize; i++) {
        check = target - nums[i];
        if (max_val > 0 && check <= max_val && check >= 0 &&
            (result = max_ptr[check]) != -1 && result != i) {
            ans[1] = i;
            ans[0] = result;
            break;
        }

        if (min_val < 0 && check >= min_val && check <= 0 &&
            (result = min_ptr[-check]) != -1 && result != i) {
            ans[1] = i;
            ans[0] = result;
            break;
        }
        if (max_ptr && nums[i] >= 0) max_ptr[nums[i]] = i;
        if (min_ptr && nums[i] <= 0) min_ptr[-nums[i]] = i;
    }
    if (max_ptr) free(max_ptr);
    if (min_ptr) free(min_ptr);
    return ans;
}

int *TwoSumOrig(int *nums, int numsSize, int target, int *returnSize) {
    for (int i = 0; i < numsSize; i++) {
        for (int j = i + 1; j < numsSize; j++) {
            int ans = nums[i] + nums[j];
            if (ans != target) continue;

            int *ret    = (int *)malloc(sizeof(int) * 2);
            ret[0]      = i;
            ret[1]      = j;
            *returnSize = 2;
            return ret;
        }
    }
    return NULL;
}

int test(int *(*func)(int *nums, int numsSize, int target, int *returnSize),
         int *data, int size, int target, int *expected) {
    int ret_size;
    int *ret = func(data, size, target, &ret_size);
    if (!ret) printf("Got NULL!\n");
    assert(ret);
    printf("[");
    for (int i = 0; i < size; i++) {
        if (i > 0) printf(", ");
        printf("%d", data[i]);
    }
    printf("]\n");

    printf("[%d, %d] == [%d, %d]\n", ret[0], ret[1], expected[0], expected[1]);
    printf("%d == %d\n", target, data[ret[0]] + data[ret[1]]);
    assert((expected[0] == ret[0] && expected[1] == ret[1]) ||
           (expected[0] == ret[1] && expected[1] == ret[0]));
    assert(target == data[ret[0]] + data[ret[1]]);
    free(ret);
    return 0;
}

int run_tests(int *(*func)(int *nums, int numsSize, int target,
                           int *returnSize)) {
    setlocale(LC_NUMERIC, "en_US.UTF-8");
    long time_st = GetTimeNS();
    {
        int data[]   = { 2, 7, 11, 15 };
        int expect[] = { 0, 1 };
        test(func, data, sizeof(data) / sizeof(int), 9, expect);
    };
    {
        int data[]   = { 3, 2, 4 };
        int expect[] = { 1, 2 };
        test(func, data, sizeof(data) / sizeof(int), 6, expect);
    };
    {
        int data[]   = { 3, 3 };
        int expect[] = { 0, 1 };
        test(func, data, sizeof(data) / sizeof(int), 6, expect);
    };
    {
        int data[]   = { 1, 2, 6, 1, 2, 55, 6, 7, 3, 3 };
        int expect[] = { 8, 9 };
        test(func, data, sizeof(data) / sizeof(int), 6, expect);
    };
    {
        int data[]   = { 3, 2, 3 };
        int expect[] = { 0, 2 };
        test(func, data, sizeof(data) / sizeof(int), 6, expect);
    };
    {
        int data[]   = { 0, 4, 3, 0 };
        int expect[] = { 0, 3 };
        test(func, data, sizeof(data) / sizeof(int), 0, expect);
    };
    {
        int data[]   = { -3, 4, 3, 90 };
        int expect[] = { 0, 2 };
        test(func, data, sizeof(data) / sizeof(int), 0, expect);
    };
    {
        int data[]   = { -10, -1, -18, -19 };
        int expect[] = { 1, 2 };
        test(func, data, sizeof(data) / sizeof(int), -19, expect);
    };
    {
        int data[]   = { 0, 3, -3, 4, -1 };
        int expect[] = { 0, 4 };
        test(func, data, sizeof(data) / sizeof(int), -1, expect);
    };
    {
        int data[]   = { 500000000, 2, 4, 500000000 };
        int expect[] = { 0, 3 };
        test(func, data, sizeof(data) / sizeof(int), 1000000000, expect);
    };
    {
        int expect[] = { 9998, 9999 };
        test(func, BIG_TEST, sizeof(BIG_TEST) / sizeof(int), 19999, expect);
    };

    printf("Maybe took %'ldns\n", GetTimeNS() - time_st);
    time_st = GetTimeNS();

    return 0;
}

int main() {
    Hashmap *map = InitMap();
    Put(map, 6, 5);
    Put(map, 6'000, 10);
    Put(map, 6'000'000, 10);

    printf("%d\n", Get(map, 6));
    printf("%d\n", Get(map, 6'000'000));
    run_tests(TwoSumHash);
    // run_tests(TwoSumOrig);
    return 0;
}
