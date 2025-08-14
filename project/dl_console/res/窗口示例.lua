function update()
    log("hello dl! 22")
    gfx:Rectangle2D({100, 100}, {500, 500})
end

print "xxxx"
log("hello dl!")

local param = ParamWindow()
param.title = "dl lua"
system:SetFuncRun("update")
system:Start(param)


log("end")