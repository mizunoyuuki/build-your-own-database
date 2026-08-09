/* イテレータの理解のため自分で考えて実装 */

# include<stdlib.h>
# include<stdio.h>
# include<stdbool.h>

typedef struct Iterator Iterator;
struct Iterator {
	bool (*next)(Iterator* self, long long* out);
};

typedef struct FibIterator FibIterator;
struct FibIterator {
	Iterator base;
	long long a, b;
};

static bool fib_next(Iterator* self, long long* out){
	FibIterator* fib = (FibIterator*)self;
	*out = fib->a;
	long long n = fib->a + fib->b;
	fib->a = fib->b;
	fib->b = n;

	return true;
}

void fib_iter(FibIterator* fib){
	fib->a = 0;
	fib->b = 1;
	fib->base.next = fib_next;

	return;
}

typedef struct FilterIterator FilterIterator;
struct FilterIterator {
	Iterator base;
	Iterator* src;
	bool (*pred)(long long);
};

static bool filter_next(Iterator* self, long long* out){
	FilterIterator* filter = (FilterIterator*)self;
	long long x;
	while (filter->src->next(filter->src, &x)){
		if (filter->pred(x)){
			*out = x;
			return true;
		}
	}

	return false;
}

void filter_iter(FilterIterator* filter, Iterator* src, bool (*pred)(long long)){
	filter->base.next = filter_next;
	filter->src = src;
	filter->pred = pred;
	return;
}

typedef struct TakeIterator TakeIterator;
struct TakeIterator {
	Iterator base;
	Iterator* src;
	long long remaining;
};

static bool take_next(Iterator *self, long long* out){
	TakeIterator *take = (TakeIterator*)self;
	while(take->remaining--){
		take->src->next(take->src, out);
		return true;
	}

	return false;
}

void take_iter(TakeIterator *take, Iterator* src, long long remaining){
	take->base.next = take_next;
	take->remaining = remaining;
	take->src = src;

	return;
}

bool is_dev3(long long x) { return x % 3 == 0; }


int main(void){
	FibIterator fib; fib_iter(&fib);

	FilterIterator fil; filter_iter(&fil, (Iterator*)&fib, is_dev3);

	TakeIterator take; take_iter(&take, (Iterator*)&fil, 10);

	long long x;

	while(take.base.next((Iterator*)&take, &x)){
		printf("%lld\n", x);
	}

	return 0;
}
