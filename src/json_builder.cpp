#include "json_builder.h"
#include "json.h"

#include <stdexcept>
#include <utility>

namespace json {

using namespace std::string_literals;

Builder::Builder() {
    nodes_stack_.emplace_back(&root_);
}

Builder::DictValueContext Builder::Key(std::string const& key) {
    if (nodes_stack_.empty()) {
        throw std::logic_error("Json object is completed"s);
    }
    auto *back_node_ptr = nodes_stack_.back();
    if (!back_node_ptr->IsMap()) {
        throw std::logic_error(__func__ + " in a wrong context"s);
    } 
    auto& map = std::get<Dict>(back_node_ptr->GetValue());
    nodes_stack_.emplace_back(&map[key]);
    return DictValueContext(BaseContext(*this));
};

Builder::BaseContext Builder::Value(json::Node::Value value) {
    if (nodes_stack_.empty()) {
        throw std::logic_error("Json object is completed"s);
    }
    // after Key, StartArray, ..Value.Value
    auto *back_node_ptr = nodes_stack_.back();
    if (back_node_ptr->IsArray()) {
        auto& vec = std::get<Array>(back_node_ptr->GetValue());
        vec.emplace_back(value);
    } else if (back_node_ptr->IsNull()) {
        back_node_ptr->GetValue() = std::move(value);
        nodes_stack_.pop_back();
    } else {
        throw std::logic_error(__func__ + " in a wrong context"s);
    }
    return BaseContext(*this);
};

Builder::DictItemContext Builder::StartDict() {
    if (nodes_stack_.empty()) {
        throw std::logic_error("Json object is completed"s);
    }
    // after Key, StartArray, ..Value.Value
    auto *back_node_ptr = nodes_stack_.back();
    if (back_node_ptr->IsArray()) {
        auto& vec = std::get<Array>(back_node_ptr->GetValue());
        vec.emplace_back(Dict());
        nodes_stack_.push_back(&vec.back());
    } else if (back_node_ptr->IsNull()) {
        back_node_ptr->GetValue() = Dict();
    }
    return DictItemContext{BaseContext(*this)};
};

Builder::ArrayItemContext Builder::StartArray() {
    if (nodes_stack_.empty()) {
        throw std::logic_error("Json object is completed"s);
    }
    // after Key, StartArray ..Value.Value }
    auto *back_node_ptr = nodes_stack_.back();
    if (back_node_ptr->IsArray()) {
        auto& vec = std::get<Array>(back_node_ptr->GetValue());
        vec.emplace_back(Array());
        nodes_stack_.push_back(&vec.back());
    } else if (back_node_ptr->IsNull()) {
        back_node_ptr->GetValue() = Array();
    } else {
        throw std::logic_error(__func__ + " in a wrong context"s);
    }
    return ArrayItemContext(BaseContext(*this));
};

Builder::BaseContext Builder::EndDict() {
    if (nodes_stack_.empty()) {
        throw std::logic_error("Json object is completed"s);
    }
    auto *back_node_ptr = nodes_stack_.back();
    if (!back_node_ptr->IsMap()) {
        throw std::logic_error(__func__ + " in a wrong context"s);
    }
    nodes_stack_.pop_back();
    return BaseContext(*this);
};

Builder::BaseContext Builder::EndArray() {
    if (nodes_stack_.empty()) {
        throw std::logic_error("Json object is completed"s);
    }
    auto *back_node_ptr = nodes_stack_.back();
    if (!back_node_ptr->IsArray()) {
        throw std::logic_error(__func__ + " in a wrong context"s);
    }
    nodes_stack_.pop_back();
    return BaseContext(*this);
};

json::Node Builder::Build() {
    if (!nodes_stack_.empty()) {
        throw std::logic_error("Build not completed object"s);
    }
    return root_;
};

Builder::BaseContext::BaseContext(Builder& builder) : builder_(builder) {}
Node Builder::BaseContext::Build() {
    return builder_.Build();
}

Builder::DictValueContext Builder::BaseContext::Key(std::string const& key) {
    return builder_.Key(key);
}

Builder::BaseContext Builder::BaseContext::Value(Node::Value value) {
    return builder_.Value(std::move(value));
}

Builder::DictItemContext Builder::BaseContext::StartDict() {
    return builder_.StartDict();
}

Builder::ArrayItemContext Builder::BaseContext::StartArray() {
    return builder_.StartArray();
}

Builder::BaseContext
Builder::BaseContext::EndDict() {
    return builder_.EndDict();
}

Builder::BaseContext
Builder::BaseContext::EndArray() {
    return builder_.EndArray();
}

Builder::DictItemContext Builder::DictValueContext::Value(Node::Value value) {
    return DictItemContext(BaseContext::builder_.Value(std::move(value)));
}

Builder::ArrayItemContext Builder::ArrayItemContext::Value(Node::Value value) {
    return ArrayItemContext(BaseContext::builder_.Value(std::move(value)));
}

}  // namespace json