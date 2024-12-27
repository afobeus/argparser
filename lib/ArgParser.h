#pragma once

#include "Argument.h"

namespace ArgumentParser {



class ArgParser {
    friend Argument& Argument::Positional();
    friend void Argument::CallDelDefault() const;

public:
    explicit ArgParser(const std::string& parser_description);
    Argument& AddStringArgument(const std::string& full_name, const std::string& description="");
    Argument& AddStringArgument(char short_name, const std::string& full_name,
                               const std::string& description="");
    Argument& AddIntArgument(const std::string& full_name, const std::string& description="");
    Argument& AddIntArgument(char short_name, const std::string& full_name,
                            const std::string& description="");
    Argument& AddFlag(const std::string& full_name, const std::string& description="");
    Argument& AddFlag(char short_name, const std::string& full_name, const std::string& description="");

    bool Parse(const std::vector<std::string>& arg);
    bool Parse(int argc, char** argv);
    std::string GetStringValue(const std::string& full_name, int index=0);
    int GetIntValue(const std::string& full_name, int index=0);
    bool GetFlag(const std::string& full_name);

    void AddHelp(const std::string& full_name, const std::string& help_description="");
    void AddHelp(char short_name, const std::string& full_name, const std::string& help_description="");
    bool Help();
    std::string HelpDescription();

private:
    AvlTree<Argument> bst_;
    std::string description_;
    Node<Argument>* nodes_by_short_name_['z' - 'a' + 1] = {nullptr};
    std::vector<Argument*> positional_storage_{};
    std::string help_name_;
    bool help_called_;
    int needed_argument_count_;

    template<typename ValueType>
    ValueType GetValue(const std::string& full_name, int index=0);
    template<typename ValueType>
    Argument& AddArgument(const std::string& full_name, const std::string& param_description, char short_name='\0');

    bool ProcessValue(Argument* argument, const std::string& value);
    bool ProcessNamedArgument(const std::vector<std::string>& arg, int& cur_index);
    void AddPositional(Argument* argument);
    void DeleteDefaultFromCount();
};

} // namespace ArgumentParser