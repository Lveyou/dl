package com.lveyou.dltest;

import android.app.Activity;
import android.content.Context;
import android.os.Environment;

import java.io.File;
import java.util.Objects;

public class FileUtil {
    Context _context;
    public FileUtil(Context context) {
        _context = context;
    }
    //! 返回外部私有目录
    public String GetPathStorage() {
        String StorageState = Environment.getExternalStorageState();
        if(!Objects.equals(StorageState, "mounted"))
            return "";
        File dir = _context.getExternalFilesDir(null);
        return dir.toString();
    }
    //! 返回内部目录
    public String GetPathPrivate() {
        File dir = _context.getFilesDir();
        return dir.toString();
    }
    //! 返回公共目录
    public String GetPathPublic() {
        String StorageState = Environment.getExternalStorageState();
        if(!Objects.equals(StorageState, "mounted"))
            return "";
        File dir = Environment.getExternalStorageDirectory();
        return dir.toString();
    }
}
