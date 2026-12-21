// Copyright 2026 Netxonica. All Rights Reserved.
#include "Core/File.hpp"
#include <fstream>
#include "Core/Error.hpp"

namespace Axiom::Core::File
{
    [[nodiscard]] auto Write(const std::filesystem::path& path, const std::string_view content)
    noexcept -> bool
    {
        std::ofstream stream{path, std::ios::out bitor std::ios::binary};
        if(not stream.is_open())
            return false;
        stream << content;
        if(not stream.good())
            return false;
        stream.flush();
        if(not stream.good())
            return false;
        stream.close();
        return stream.good();
    }

    [[nodiscard]] auto Exists(const std::filesystem::path& path) noexcept -> bool
    {
        return std::filesystem::is_regular_file(path);
    }

    [[nodiscard]] auto Read(const std::filesystem::path& path) noexcept -> std::optional<std::
    string>
    {
        std::error_code ec;
        const std::size_t size = std::filesystem::file_size(path, ec) + 1uz;
        if(ec)
        {
            Error{13uz, path.c_str()}.report();
            return std::nullopt;
        }
        std::string content;
        bool result = false;
        content.resize_and_overwrite(size, [path, &result](char* data, const std::size_t rsize)
        noexcept
        {
            const std::size_t psize = rsize - 1uz;
            data[psize] = '\n';
            std::ifstream stream(path, std::ios_base::binary);
            if(not stream.is_open() or stream.fail())
            {
                result = true;
                return rsize;
            }
            stream.read(data, static_cast<std::streamsize>(psize));
            if(not stream)
                result = true;
            return rsize;
        });
        if(result)
        {
            Error{13uz, path.c_str()}.report();
            return std::nullopt;
        }
        return content;
    }
}