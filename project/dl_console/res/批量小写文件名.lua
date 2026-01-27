local path_src = g_file.GetAbsolute("./src/")
local path_out = g_file.GetAbsolute("./out/")

-- 创建输出目录
g_file.CreateFolder(path_out)
g_file.Copy(path_src, path_out, g_file.CopyMode.OVERRIDE, true)

local ret_files = g_file.GetPathFileAll(path_out)

for key, value in pairs(ret_files) do

    local path = g_file.GetFilePath(value)
    local filename = g_file.GetFileName(value)
    local out = path .. string.lower(filename)

    g_file.Rename(value, out)

    print(value.."->"..out)
end

print "此工具会批量修改src文件夹的所有文件名为小写"

system "pause"