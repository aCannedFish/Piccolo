#pragma once

#include "runtime/core/base/macro.h"
#include "runtime/core/meta/serializer/serializer.h"

#include <filesystem>
#include <fstream>
#include <functional>
#include <sstream>
#include <string>

#include "_generated/serializer/all_serializer.h"

namespace Piccolo
{
    /// 管理资产的生命周期、缓存与访问入口。
    class AssetManager
    {
    public:
        template<typename AssetType>
        /// 解析相对资产 URL，读取 JSON，并用生成的 Serializer 填充目标资源类型。
        bool loadAsset(const std::string& asset_url, AssetType& out_asset) const
        {
            // 资产 URL 统一交给 ConfigManager 解析，避免调用方依赖当前工作目录。
            std::filesystem::path asset_path = getFullPath(asset_url);
            std::ifstream asset_json_file(asset_path);
            if (!asset_json_file)
            {
                LOG_ERROR("open file: {} failed!", asset_path.generic_string());
                return false;
            }

            std::stringstream buffer;
            buffer << asset_json_file.rdbuf();
            std::string asset_json_text(buffer.str());

            // json11 负责语法解析，Serializer 负责把字段写入具体资源结构。
            std::string error;
            auto&&      asset_json = Json::parse(asset_json_text, error);
            if (!error.empty())
            {
                LOG_ERROR("parse json file {} failed!", asset_url);
                return false;
            }

            Serializer::read(asset_json, out_asset);
            return true;
        }

        template<typename AssetType>
        /// 把资源对象序列化为 JSON，并写入相对资产 URL 指定的文件。
        bool saveAsset(const AssetType& out_asset, const std::string& asset_url) const
        {
            std::ofstream asset_json_file(getFullPath(asset_url));
            if (!asset_json_file)
            {
                LOG_ERROR("open file {} failed!", asset_url);
                return false;
            }

            // 生成代码提供具体资源类型的写入特化，dump 只负责生成 JSON 文本。
            auto&&        asset_json      = Serializer::write(out_asset);
            std::string&& asset_json_text = asset_json.dump();

            // write to file
            asset_json_file << asset_json_text;
            asset_json_file.flush();

            return true;
        }

        /// 把资产相对路径解析为资产目录下的规范化完整路径。
        std::filesystem::path getFullPath(const std::string& relative_path) const;

    };
} // namespace Piccolo
