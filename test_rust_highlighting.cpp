// 测试 Rust 语法高亮的简单示例
#include "src_cpp/TextEditor.h"
#include <iostream>

int main() {
    TextEditor editor;
    
    // 设置 Rust 语言定义
    editor.SetLanguageDefinition(TextEditor::LanguageDefinition::Rust());
    
    // 设置一些 Rust 示例代码
    std::string rustCode = R"(
// Rust 示例代码
fn main() {
    let x: i32 = 42;
    let mut y = vec![1, 2, 3];
    
    println!("Hello, Rust!");
    
    match x {
        0 => println!("zero"),
        1..=10 => println!("one to ten"),
        _ => println!("something else"),
    }
    
    for i in 0..10 {
        y.push(i);
    }
}

struct Point {
    x: f64,
    y: f64,
}

impl Point {
    fn new(x: f64, y: f64) -> Self {
        Point { x, y }
    }
}
)";
    
    editor.SetText(rustCode);
    
    std::cout << "Rust 语法高亮已设置！" << std::endl;
    std::cout << "语言: " << editor.GetLanguageDefinition().mName << std::endl;
    
    return 0;
}
