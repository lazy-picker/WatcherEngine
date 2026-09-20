#include <cstdint>
#include <string>
#include <vector>
class Shader{
    public:

        Shader();
        static std::vector<std::uint32_t> ReadShader(std::string);
};
