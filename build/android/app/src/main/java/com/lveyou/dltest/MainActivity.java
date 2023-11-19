package com.lveyou.dltest;

import androidx.appcompat.app.AppCompatActivity;

import android.os.Bundle;
import android.os.Environment;
import android.util.Log;

import java.io.File;
import java.util.Objects;

public class MainActivity extends AppCompatActivity {

    // Used to load the 'dltest' library on application startup.
    static {
        System.loadLibrary("dltest");
        Log.i("dl", "加载dl库完成！");
    }

    @Override
    protected void onCreate(Bundle savedInstanceState) {
        super.onCreate(savedInstanceState);
        setContentView(R.layout.activity_main);
        dl_android_main();
    }

    //! 入口函数
    public native void dl_android_main();

    //! 返回外部私有目录
    public String GetPathApplication()
    {
        String StorageState = Environment.getExternalStorageState();
        if(!Objects.equals(StorageState, "mounted"))
            return "";
        File dir = this.getExternalFilesDir(null);
        return dir.toString();
    }
    //! 返回内部目录
    public String GetPathPrivate()
    {
        File dir = this.getFilesDir();
        return dir.toString();
    }
    //! 返回公共目录
    public String GetPathPublic()
    {
        String StorageState = Environment.getExternalStorageState();
        if(!Objects.equals(StorageState, "mounted"))
            return "";
        File dir = Environment.getExternalStorageDirectory();
        return dir.toString();
    }
}