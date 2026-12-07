package com.nexgen.engine.ui

import android.app.Activity
import android.os.Bundle
import android.widget.Button
import android.widget.TextView
import com.nexgen.engine.EngineBridge
import com.nexgen.engine.R

/**
 * Phase-1 launcher.  It is deliberately minimal: it displays the engine name
 * and the native engine version, retrieved through JNI, and lets the user
 * re-initialize the engine with a button.  The visual editor described in the
 * project charter replaces this screen in later phases.
 */
class MainActivity : Activity() {

    private lateinit var nameText: TextView
    private lateinit var versionText: TextView
    private lateinit var refreshButton: Button

    override fun onCreate(savedInstanceState: Bundle?) {
        super.onCreate(savedInstanceState)
        setContentView(R.layout.activity_main)

        nameText = findViewById(R.id.engineName)
        versionText = findViewById(R.id.versionText)
        refreshButton = findViewById(R.id.refreshButton)

        nameText.text = EngineBridge.getEngineName()
        updateVersion()

        refreshButton.setOnClickListener {
            EngineBridge.initialize()
            updateVersion()
        }
    }

    private fun updateVersion() {
        val version = EngineBridge.getEngineVersion()
        val initialized = EngineBridge.isInitialized()
        val status = if (initialized) "running" else "not initialized"
        versionText.text = getString(R.string.version_format, version, status)
    }
}
