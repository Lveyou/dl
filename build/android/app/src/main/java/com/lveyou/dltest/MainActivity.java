package com.lveyou.dltest;

import androidx.appcompat.app.AppCompatActivity;

import android.os.Bundle;
import android.util.Log;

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

    public native void dl_android_main();
}