local path_src = g_file.GetAbsolute("./src/")
local path_out = g_file.GetAbsolute("./out/")
local scale = 0.5

-- 创建输出目录
g_file.CreateFolder(path_out)

local ret_files = g_file.GetPathFileAll(path_src, Img.REGEX_FORMAT, false)

for key, value in pairs(ret_files) do
    -- 
    local img = createImage(value);
    local out = path_out .. g_file.GetRelative(value, path_src)
    out = String.ReplaceExtension(out, "png")

    local img_out = Img.ResizeImage(img, scale)
    delete(img)
    saveImage(img_out, out)
    delete(img_out)

    -- 锚点文件处理
    local mata_name = String.EraseFilename(value)
    mata_name = mata_name .. "Placements/".. String.GetFileStem(value) .. ".txt"
    local out_name = String.EraseFilename(out)
    g_file.CreateFolder(out_name .. "Placements/")
    out_name = out_name .. "Placements/".. String.GetFileStem(value) .. ".txt"
    

    local str = g_file.GetString(mata_name)
    if #str > 0 then
        print(str)
        local pos = String.toPosition2(str, '\n')
        pos[1] = math.floor(pos[1] * scale)
        pos[2] = math.floor(pos[2] * scale)
        str = pos[1]..'\n'..pos[2]

        g_file.SaveString(str, out_name)
    end

    print(value .. "->" .. out)
end

print "此工具会批量缩放src文件夹的所有图片，若只是统一转换为png，则scale填1"

system "pause"
