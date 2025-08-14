local ret_files = g_file.GetPathFileAll("./")

for key, value in pairs(ret_files) do
    

    local path = g_file.GetFilePath(value)
    local filename = g_file.GetFileName(value)
    local new_name = path .. string.lower(filename)
    g_file.Rename(value, new_name)

    print(value.."->"..new_name)
end

print "此工具会批量修改当前文件夹的所有文件名为小写"

system "pause"