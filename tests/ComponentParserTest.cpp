#include <gtest/gtest.h>
#include "dsannotation/parsing/ComponentParser.h"
#include "dsannotation/core/ErrorCollector.h"
#include "dsannotation/core/Component.h"

class ComponentParserTest : public ::testing::Test {
protected:
    dsannotation::parsing::ComponentParser parser;
};

