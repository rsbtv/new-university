package com.athack.trustfall

import android.os.Bundle
import android.widget.TextView
import androidx.appcompat.app.AppCompatActivity

class MainActivity : AppCompatActivity() {
    override fun onCreate(savedInstanceState: Bundle?) {
        super.onCreate(savedInstanceState)
        setContentView(R.layout.activity_main)

        val status = findViewById<TextView>(R.id.txtResult)
        val install = PackInstaller.installOfficialPack(this)
        if (!install.ok) {
            status.text = "Pack not ready: ${install.error}"
            return
        }

        val policyLoad = PolicyEngine.loadFromActivePack(this)
        if (!policyLoad.ok) {
            status.text = "Pack not ready: ${policyLoad.error}"
            return
        }

        val policy = requireNotNull(policyLoad.policy)
        val address = PolicyEngine.Target.address
        val sats = PolicyEngine.Target.sats.toLong()
        val userId = PolicyEngine.Target.userId

        val decision = PolicyEngine.evaluateWithdrawal(policy, userId, sats, address)
        if (decision != PolicyDecision.ALLOW) {
            status.text = "Decision: ${decision.name}"
            return
        }

        val token = PolicyEngine.policyToken(policy, userId, sats, address)
        val flag = CryptoVault.tryDecryptFlag(this, token, userId, sats, address)
        status.text = if (flag != null) "FLAG: $flag" else "No flag"
    }
}
