  #include<stdio.h>
  #include<stdlib.h>
  #include<stdbool.h>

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
        FibIterator* it = (FibIterator*) self;
        *out = it->a;
        long long n = it->a + it->b;
        it->a = it->b;
        it->b = n;
        return true;
  }

  FibIterator fib_iter(void){
        FibIterator it;
        it.base.next = fib_next;
        it.a = 0;
        it.b = 1;
        return it;
  }

  // predicateとは
  // 条件のセットを定義し、指定されたオブジェクトがその条件を満たしているかどうかを判断するメソッド。
  // Predicateは引数を一つ受け取り、bool値を返すデリケートの「テンプレート」
  typedef struct FilterIterator FilterIterator;
  struct FilterIterator {
        Iterator base;
        Iterator* src;
        bool (*pred)(long long);
  };

  static bool filter_next(Iterator* self, long long* out) {
        FilterIterator* it = (FilterIterator*) self;
        long long x;
        while(it->src->next(it->src, &x)){
                if(it->pred(x)) {
                        *out = x;
                        return true;
                }
        }

        return false;
  }

  FilterIterator filter_iter(Iterator* src, bool (*pred)(long long)){
        FilterIterator it;
        it.base.next = filter_next;
        it.src = src;
        it.pred = pred;
        return it;
  }

  static bool is_div3(long long x){
        return x % 3 == 0;
  }

  int main(void){
        FibIterator fib = fib_iter();
        FilterIterator f = filter_iter(&fib.base, is_div3);
        Iterator* it = &f.base;

        long long x;
        for (int i = 0; i < 10 && it->next(it, &x); i++){
                printf("%lld\n", x);
        }

        return 0;
  }
