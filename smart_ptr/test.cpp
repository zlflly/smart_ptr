#include "smart_ptr.h"

#include <cassert>
#include <iostream>

using std::cout;
using std::endl;

struct MyStruct {
    MyStruct() = default;
    MyStruct(int a, int b) : a(a), b(b) {}

    int a = 0;
    int b = 0;

    ~MyStruct() {
        cout << "MyStruct destroyed" << endl;
    }
};

// 测试基本功能
void test_basic_functionality() {
    cout << "Testing basic functionality..." << endl;

    // 测试构造函数
    MyStruct* s = new MyStruct();
    s->a = 10;
    s->b = 20;

    smart_ptr<MyStruct> sp(s);

    assert(sp->a == 10);
    assert(sp->b == 20);
    assert((*sp).a == 10);

    cout << "Basic functionality test passed!" << endl;
}

// 测试拷贝构造
void test_copy_constructor() {
    cout << "Testing copy constructor..." << endl;

    smart_ptr<MyStruct> sp1(new MyStruct(100, 200));
    smart_ptr<MyStruct> sp2(sp1);  // 拷贝构造

    assert(sp1->a == 100);
    assert(sp2->a == 100);
    assert(!sp1.unique());
    assert(!sp2.unique());

    cout << "Copy constructor test passed!" << endl;
}

// 测试赋值操作符
void test_assignment_operator() {
    cout << "Testing assignment operator..." << endl;

    smart_ptr<MyStruct> sp1(new MyStruct(100, 200));
    smart_ptr<MyStruct> sp2;

    assert(sp2.get() == nullptr);
    // sp2 默认构造之后，不应该指向任何对象，也即内部裸指针应该是 nullptr

    sp2 = sp1; // 赋值操作

    assert(sp1->a == 100);
    assert(sp2->a == 100);
    assert(!sp1.unique());
    assert(!sp2.unique());

    cout << "Assignment operator test passed!" << endl;
}

// 测试 make_smart 函数
void test_make_smart() {
    cout << "Testing make_smart function..." << endl;

    auto sp = make_smart<MyStruct>(100, 200);

    assert(sp->a == 100);
    assert(sp->b == 200);

    cout << "Make_smart function test passed!" << endl;
}

// 测试 reset 功能
void test_reset() {
    cout << "Testing reset function..." << endl;

    smart_ptr<MyStruct> sp(new MyStruct(10, 20));
    assert(sp->a == 10);

    sp.reset(new MyStruct(30, 40));
    assert(sp->a == 30);
    assert(sp->b == 40);

    cout << "Reset function test passed!" << endl;
}

// 测试 release 功能 
void test_release() {
    cout << "Testing release function..." << endl;

    smart_ptr<MyStruct> sp(new MyStruct(100, 200));
    assert(sp.unique());
    

    MyStruct* raw_ptr = sp.release();  // release 会释放所有权
    assert(raw_ptr != nullptr);
    assert(raw_ptr->a == 100);
    assert(raw_ptr->b == 200);
    assert(sp.get() == nullptr);  // sp 不再拥有对象

    delete raw_ptr;  // 需要手动删除

    cout << "Release function test passed!" << endl;
}

// 测试布尔转换
void test_bool_conversion() {
    cout << "Testing bool conversion..." << endl;

    smart_ptr<MyStruct> sp1(new MyStruct());
    smart_ptr<MyStruct> sp2;

    assert(sp1);   // 应该为 true，因为有有效指针
    assert(!sp2);  // 应该为 false，因为没有指针

    sp2.reset(new MyStruct());
    assert(sp2);  // 现在应该为 true

    sp2.reset();   // 重置为空
    assert(!sp2);  // 应该为 false

    cout << "Bool conversion test passed!" << endl;
}

// 测试自定义 deleter
void test_custom_deleter() {
    cout << "Testing custom deleter..." << endl;

    bool deleter_called = false;
    auto custom_deleter = [&deleter_called](MyStruct* ptr) {
        deleter_called = true;
        delete ptr;
        cout << "Custom deleter called!" << endl;
    };

    {
        smart_ptr<MyStruct> sp(new MyStruct(5, 10), custom_deleter);
        assert(sp->a == 5);
        assert(sp->b == 10);
    }  // sp 在此处销毁

    assert(deleter_called);  // 自定义删除器应该被调用

    cout << "Custom deleter test passed!" << endl;
}

int main()
{
    cout << "Starting comprehensive tests..." << endl;

    test_basic_functionality();
    test_copy_constructor();
    test_assignment_operator();
    test_make_smart();
    test_reset();
    test_release();
    test_bool_conversion();
    test_custom_deleter();

    cout << "All tests passed!" << endl;

    // 最后测试原始示例
    cout << "\nRunning original example..." << endl;
    MyStruct* s = new MyStruct();
    s->a = 10;
    s->b = 20;

    smart_ptr<MyStruct> sp(s);

    cout << sp->a << endl;
    cout << sp->b << endl;
    cout << (*sp).a << endl;

    auto sp2 = make_smart<MyStruct>(100, 200);
    cout << sp2->a << endl;
    cout << sp2->b << endl;

    auto p = sp2.release();
    cout << p->a << endl;
    cout << p->b << endl;
    delete p;

    return 0;
}
