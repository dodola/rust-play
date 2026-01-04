#include "TemplateManager.h"

TemplateManager::TemplateManager() {
    InitializeTemplates();
}

TemplateManager::~TemplateManager() {
}

const std::vector<CodeTemplate>& TemplateManager::GetTemplates() const {
    return m_Templates;
}

const CodeTemplate* TemplateManager::GetTemplate(size_t index) const {
    if (index >= m_Templates.size()) {
        return nullptr;
    }
    return &m_Templates[index];
}

void TemplateManager::InitializeTemplates() {
    m_Templates = {
        {
            "Hello World",
            "Basic Hello World program",
            R"(fn main() {
    println!("Hello, World!");
})"
        },
        {
            "Variables and Types",
            "Demonstrates variable declarations and types",
            R"(fn main() {
    let x = 5;
    let y: i32 = 10;
    let z = x + y;
    
    println!("x = {}, y = {}, z = {}", x, y, z);
    
    let is_true = true;
    let character = 'A';
    let string = "Hello";
    
    println!("Boolean: {}, Char: {}, String: {}", is_true, character, string);
})"
        },
        {
            "Functions",
            "Function definitions and calls",
            R"(fn main() {
    let result = add(5, 3);
    println!("5 + 3 = {}", result);
    
    greet("World");
}

fn add(a: i32, b: i32) -> i32 {
    a + b
}

fn greet(name: &str) {
    println!("Hello, {}!", name);
})"
        },
        {
            "Structs",
            "Struct definition and usage",
            R"(struct Person {
    name: String,
    age: u32,
}

impl Person {
    fn new(name: String, age: u32) -> Person {
        Person { name, age }
    }
    
    fn greet(&self) {
        println!("Hello, my name is {} and I'm {} years old.", self.name, self.age);
    }
}

fn main() {
    let person = Person::new(String::from("Alice"), 30);
    person.greet();
})"
        },
        {
            "Error Handling",
            "Result and Option types",
            R"(fn divide(a: f64, b: f64) -> Result<f64, String> {
    if b == 0.0 {
        Err(String::from("Division by zero"))
    } else {
        Ok(a / b)
    }
}

fn main() {
    match divide(10.0, 2.0) {
        Ok(result) => println!("Result: {}", result),
        Err(e) => println!("Error: {}", e),
    }
    
    match divide(10.0, 0.0) {
        Ok(result) => println!("Result: {}", result),
        Err(e) => println!("Error: {}", e),
    }
})"
        },
        {
            "Vectors",
            "Working with vectors",
            R"(fn main() {
    let mut numbers = vec![1, 2, 3, 4, 5];
    
    println!("Original: {:?}", numbers);
    
    numbers.push(6);
    println!("After push: {:?}", numbers);
    
    for num in &numbers {
        println!("Number: {}", num);
    }
    
    let sum: i32 = numbers.iter().sum();
    println!("Sum: {}", sum);
})"
        }
    };
}
