local path_src = g_file.GetAbsolute("./src/")
local path_out = g_file.GetAbsolute("./out/")
local scale = 0.5

-- 创建输出目录
g_file.CreateFolder(path_out)

local ret_files = g_file.GetPathFileAll(path_src, Img.REGEX_FORMAT, false)

for key, value in pairs(ret_files) do
    local img = createImage(value);
    local out = path_out .. g_file.GetRelative(value, path_src)
    out = String.ReplaceExtension(out, "png")

    local img_out = Img.ResizeImage(img, scale)
    delete(img)
    saveImage(img_out, out)
    delete(img_out)


    print(value .. "->" .. out)
end

print "此工具会批量修改src文件夹的所有文件名为小写"

system "pause"
