function update()
    log("额 hello dl! 22")
    g_gfx:Rectangle2D({100, 100}, {500, 500})
end

print "xxxx"
log("hello dl!")

local param = ParamWindow()
param.title = "dl lua"
g_system:SetFuncRun("update")
g_system:Start(param)


log("end")