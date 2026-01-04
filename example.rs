// Rust 语法高亮测试文件
use std::collections::HashMap;
use std::io::{self, Write};

/// 这是一个文档注释
/// 用于描述函数功能
fn fibonacci(n: u32) -> u64 {
    match n {
        0 => 0,
        1 => 1,
        _ => fibonacci(n - 1) + fibonacci(n - 2),
    }
}

// 结构体定义
struct Point<T> {
    x: T,
    y: T,
}

impl<T> Point<T> 
where
    T: std::ops::Add<Output = T> + std::ops::Mul<Output = T> + Copy,
{
    fn new(x: T, y: T) -> Self {
        Point { x, y }
    }
}

// 枚举定义
enum Message {
    Quit,
    Move { x: i32, y: i32 },
    Write(String),
    ChangeColor(u8, u8, u8),
}

// Trait 定义
trait Drawable {
    fn draw(&self);
}

impl Drawable for Point<f64> {
    fn draw(&self) {
        println!("Drawing point at ({}, {})", self.x, self.y);
    }
}

// 异步函数
async fn fetch_data(url: &str) -> Result<String, Box<dyn std::error::Error>> {
    // 模拟异步操作
    Ok(format!("Data from {}", url))
}

// 泛型函数
fn largest<T: PartialOrd>(list: &[T]) -> &T {
    let mut largest = &list[0];
    
    for item in list {
        if item > largest {
            largest = item;
        }
    }
    
    largest
}

// 宏使用示例
macro_rules! say_hello {
    () => {
        println!("Hello!");
    };
    ($name:expr) => {
        println!("Hello, {}!", $name);
    };
}

fn main() {
    // 变量绑定
    let x = 5;
    let mut y = 10;
    const MAX_POINTS: u32 = 100_000;
    static LANGUAGE: &str = "Rust";
    
    // 数字字面量测试
    let decimal = 98_222;
    let hex = 0xff;
    let octal = 0o77;
    let binary = 0b1111_0000;
    let byte = b'A';
    let float = 3.14159_f64;
    
    // 字符串测试
    let s1 = "Hello, world!";
    let s2 = r#"Raw string with "quotes""#;
    let s3 = r###"Multiple # symbols"###;
    
    // 字符测试
    let c1 = 'a';
    let c2 = '\n';
    let c3 = '\u{1F600}'; // emoji
    
    // 集合操作
    let mut map = HashMap::new();
    map.insert("key1", 42);
    map.insert("key2", 100);
    
    let numbers = vec![1, 2, 3, 4, 5];
    let doubled: Vec<i32> = numbers.iter().map(|x| x * 2).collect();
    
    // 模式匹配
    let msg = Message::Move { x: 10, y: 20 };
    match msg {
        Message::Quit => println!("Quit"),
        Message::Move { x, y } => println!("Move to ({}, {})", x, y),
        Message::Write(text) => println!("Text: {}", text),
        Message::ChangeColor(r, g, b) => println!("Color: ({}, {}, {})", r, g, b),
    }
    
    // 错误处理
    let result: Result<i32, &str> = Ok(42);
    match result {
        Ok(value) => println!("Success: {}", value),
        Err(e) => eprintln!("Error: {}", e),
    }
    
    // Option 处理
    let some_value = Some(5);
    if let Some(x) = some_value {
        println!("Got value: {}", x);
    }
    
    // 循环
    for i in 0..10 {
        if i % 2 == 0 {
            continue;
        }
        println!("{}", i);
    }
    
    let mut counter = 0;
    loop {
        counter += 1;
        if counter == 10 {
            break;
        }
    }
    
    while y > 0 {
        y -= 1;
    }
    
    // 闭包
    let add_one = |x: i32| x + 1;
    let result = add_one(5);
    
    // 宏调用
    say_hello!();
    say_hello!("Rust");
    println!("Fibonacci(10) = {}", fibonacci(10));
    assert_eq!(2 + 2, 4);
    
    // 生命周期和引用
    let r;
    {
        let x = 5;
        r = &x; // 这会导致编译错误，但用于演示语法
    }
    
    // unsafe 代码块
    unsafe {
        // 不安全操作
    }
    
    /* 多行注释
       可以跨越多行
       /* 还可以嵌套 */
    */
    
    println!("Program finished!");
}

// 单元测试
#[cfg(test)]
mod tests {
    use super::*;
    
    #[test]
    fn test_fibonacci() {
        assert_eq!(fibonacci(0), 0);
        assert_eq!(fibonacci(1), 1);
        assert_eq!(fibonacci(10), 55);
    }
}
