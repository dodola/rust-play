#pragma once

#include <string>
#include <vector>

struct CodeTemplate {
    std::string name;
    std::string description;
    std::string code;
};

class TemplateManager {
public:
    TemplateManager();
    ~TemplateManager();

    const std::vector<CodeTemplate>& GetTemplates() const;
    const CodeTemplate* GetTemplate(size_t index) const;

private:
    void InitializeTemplates();

private:
    std::vector<CodeTemplate> m_Templates;
};
