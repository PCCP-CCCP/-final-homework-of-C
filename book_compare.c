#include"book_compare.h"

//按哈希值比较（主要索引）
int compare_book_by_hash(const void* a,const void* b){
    const book* ba=(const book*)a;
    const book* bb=(const book*)b;
    return compare_pll(&ba->hash_number,&bb->hash_number);
}

//按点赞数比较
int compare_book_by_love(const void* a,const void* b){
    const book* ba=(const book*)a;
    const book* bb=(const book*)b;
    // 首先按点赞数降序排列（点赞数多的在前）
    if(ba->love_number != bb->love_number){
        return bb->love_number-ba->love_number;  // 注意：降序！
    }
    // 如果点赞数相同，按阅读量降序
    if(ba->view_number != bb->view_number){
        return bb->view_number-ba->view_number;
    }
    // 如果都相同，按名字排序（确保稳定性）
    return strcmp(ba->name,bb->name);
}

//按阅读量比较
int compare_book_by_view(const void* a,const void* b){
    const book* ba=(const book*)a;
    const book* bb=(const book*)b;
    // 按阅读量降序排列
    if(ba->view_number!=bb->view_number){
        return bb->view_number-ba->view_number;  // 降序！
    }
    // 如果阅读量相同，按点赞数降序
    if(ba->love_number!=bb->love_number){
        return bb->love_number-ba->love_number;
    }
    // 按名字排序
    return strcmp(ba->name,bb->name);
}

//按名字比较
int compare_book_by_name(const void* a,const void* b){
    const book* ba=(const book*)a;
    const book* bb=(const book*)b;
    return strcmp(ba->name,bb->name);
}

//数据释放函数
void free_book(void* data){
    if(data){
        free(data);
    }
}

void real_print_book(book* bk){
    printf("%s %d %d %s\n",bk->name,bk->view_number,bk->love_number,bk->on_line?"on_line":"off_line");
}

void print_book(void* data){
    real_print_book((book*)data);
}