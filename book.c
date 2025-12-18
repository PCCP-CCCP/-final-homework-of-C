#include "book.h"

/*图书管理器创建和销毁*/
BookManager* book_manager_create(){
    BookManager* manager=(BookManager*)malloc(sizeof(BookManager));
    if(!manager){
        return NULL;
    }
    //创建三个索引树
    manager->hash_index=splay_create(compare_book_by_hash,free_book,print_book);
    manager->love_index=splay_create(compare_book_by_love,free_book,print_book);
    manager->view_index=splay_create(compare_book_by_view,free_book,print_book);
    manager->total=0;
    return manager;
}
void book_manager_destroy(BookManager* manager){
    if(!manager)return;
    //销毁Splay树（注意：这里不释放数据，因为数据已经在上面释放了）
    splay_destroy(manager->hash_index);
    splay_destroy(manager->love_index);
    splay_destroy(manager->view_index);
    free(manager);
}

//图书操作
//添加图书到所有索引
void book_manager_add(BookManager* manager,book* new_book){
    if(!manager){
        printf("错误：图书管理器未生成！\n");
        return;
    }
    //检查是否已存在
    if(splay_find(manager->hash_index,new_book)){
        printf("错误：已存在的图书！\n");
        return;
    }
    //分配内存并复制数据
    book* book_copy=(book*)malloc(sizeof(book));
    if(!book_copy){
        return;
    }
    memcpy(book_copy,new_book,sizeof(book));
    splay_insert(manager->hash_index,book_copy);
    splay_insert(manager->love_index,book_copy);
    splay_insert(manager->view_index,book_copy);
    ++manager->total;
    return;
}

//通过哈希值删除图书
void book_manager_remove(BookManager* manager,PLL hash){
    book* found=book_manager_find(manager,hash);
    if(!found){//图书不存在
        printf("不能删除不存在的图书！\n");
        return;
    }
    //从所有索引中删除
    splay_delete(manager->hash_index,found);
    splay_delete(manager->love_index,found);
    splay_delete(manager->view_index,found);
    --manager->total;
    free_book(found);
    return;
}

//更新图书信息（需要重新索引）
void book_manager_update(BookManager* manager,PLL hash,int love_delta,int view_delta){
    book* found=book_manager_find(manager,hash);
    if(!found){//图书不存在
        printf("不能改变不存在的图书！\n");
        return;
    }
    //从love_index和view_index中删除旧数据
    splay_delete(manager->love_index,found);
    splay_delete(manager->view_index,found);
    //更新数据
    found->love_number+=love_delta;
    found->view_number+=view_delta;
    found->on_line=(!found->on_line);
    //重新插入到排序索引
    splay_insert(manager->love_index,found);
    splay_insert(manager->view_index,found);
    return;
}

//查询操作
//通过哈希值查找
book* book_manager_find(BookManager* manager,PLL hash){
    if(!manager){
        printf("错误：图书管理器未生成！\n");
        return NULL;
    }
    // 创建临时键用于查找
    book search_key;
    search_key.hash_number=hash;
    // 从hash_index中查找
    book* found=splay_find(manager->hash_index,&search_key);
    if(!found){ // 图书不存在
        printf("图书不存在！\n");
        return NULL;
    }
    return found;
}