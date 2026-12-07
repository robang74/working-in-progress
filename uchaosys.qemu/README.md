## uchaosys.qemu

This folder contains a binary copy of the uChaSys experimental embedded system provided by sources and compilation recipes available in this project:

- [github.com/robang74/uchaosys](https://github.com/robang74/uchaosys)

The project above linked is able to provide the same output in about 20m, depending on the download transfer rate. Unfortunately, these days many GNU repositories are experiencing severe downtime.

Considering that the system footprint is below 2MB, offering a binary sample makes sense independently from the outages. This snapshot is not supposed to be updated often, therefore refers to the above project link.

---

### Quick start

```sh
sh start.sh -qm 32

sh uckaos.uzp 128  | ent
sh umkaos32.gz.sh 18 | ent

sh uckaos.uzp $((128 << 6)) |
  dd bs=1M of=/dev/null status=progress
sh umkaos32.gz.sh 24 |
  dd bs=1M of=/dev/null status=progress

sh uckaos.uzp $((128 << 10)) |
  sh practrand_rng_test.uzp stdin64
sh umkaos32.gz.sh 28 |
  sh practrand_rng_test.uzp stdin64
```

The `uqemu` system emulator, here provided, supports `microvm` and `q35` machines, the `tgc` (sw) and the `kvm` (hw) acceleration, as long as the kernel module for `kvm` support and userland access privileges are granted, obviously.

It is a "frankestain" glibc-musl elf64 static binary which has **not** been extensively tested and it was designed for embedded systems in mind, not desktops. However, it passed the self-contained self-hosted test which can be considered the ultimate health check in terms of a self-sufficient static binary: it works also for the embedded systems for which it has been designed for.

**Warning**: the uchaosys v0.7.0 correctly includes the uchaos_dev.ko v0.6.5, despite the two version seems similar they are indipendent. While `ent` is a pseudorandom number sequence test provided by 3rd party, as well as the PractRand suite.

---

### Content

> [!NOTE]
> 
> The pre-compiled binaries listed below are not regularly updated compared to their related project development, but they are functional snapshots provided as courtesy for those wishing to test them before evaluating the projects (aka results first approach). Therefore, if they don't fit your expectation, ask for an update or a customised version, if any available or whatever it can be provided.

- download base url: `raw.githubusercontent.com/robang74/`
- folder: `working-in-progress/refs/heads/main/uchaosys.qemu`

The uChaoSys embedded system w/ its reduced size static linked x86_64 qemu:

- [bzImage](https://raw.githubusercontent.com/robang74/working-in-progress/refs/heads/main/uchaosys.qemu/bzImage): the customised Linux kernel, ready-to-boot compressed
- [initramfs.cpio.gz](https://raw.githubusercontent.com/robang74/working-in-progress/refs/heads/main/uchaosys.qemu/initramfs.cpio.gz): the initial root filesystem (`cpio` further customizable)
- [uqemu-system-x86_64.uzp](https://raw.githubusercontent.com/robang74/working-in-progress/refs/heads/main/uchaosys.qemu/uqemu-system-x86_64.uzp): self-extracting executable uQemu
- [uqemu-system-x86_64-roms.tgz](https://raw.githubusercontent.com/robang74/working-in-progress/refs/heads/main/uchaosys.qemu/uqemu-system-x86_64-roms.tgz): few ROM files, requested by uQemu
- [start.sh](https://github.com/robang74/working-in-progress/blob/main/uchaosys.qemu/start.sh): a snapshot of `virt/start.sh` from the uChaoSys repo

The two stochastics entropy from CPU/RAM jittering random numbers generators which uChaoSys embedded system is supposed to *sterilise` degrading them as PRNG when running in full synthetic emulation (aka 0°K VM) and still providing different hash/seed at each reboot otherwise:

- [uckaos.uzp](https://raw.githubusercontent.com/robang74/working-in-progress/refs/heads/main/uchaosys.qemu/uckaos.uzp): based on the same code running in kernel, ELF64 executable
- [umkaos32.uzp](https://raw.githubusercontent.com/robang74/working-in-progress/refs/heads/main/uchaosys.qemu/umkaos32.uzp): different code optimised for userland/speed, ELF32 executable

The random numbers generator testing suites from PractRand and NIST, both operable by command line, and provided in `.uzp` format, which requires `gzip` in the `PATH`, compressed self-extracting x86_64 executable:

- [nist-sts-newg.uzp](https://raw.githubusercontent.com/robang74/working-in-progress/refs/heads/main/uchaosys.qemu/nist-sts-newg.uzp): generated from [nist-sts-ng](https://github.com/robang74/nist-sts-ng) repo
- [practrand_rng_test.uzp](https://raw.githubusercontent.com/robang74/working-in-progress/refs/heads/main/uchaosys.qemu/practrand_rng_test.uzp): generated from [pracrand](https://github.com/robang74/pracrand) repo
- Other similar files are provided as courtesy, these two above are the suggested ones.

The following are the command line tools that provide the self-extracting executable in various aspect and format

- [gzcmd.gz.sh](https://raw.githubusercontent.com/robang74/working-in-progress/refs/heads/main/uchaosys.qemu/gzcmd.gz.sh): specialised for bash and convoluted scripts
- [uzpack](https://raw.githubusercontent.com/robang74/working-in-progress/refs/heads/main/uchaosys.qemu/uzpack): specialised for ELF binaries or python scripts
- [uzpexec](https://raw.githubusercontent.com/robang74/working-in-progress/refs/heads/main/uchaosys.qemu/uzpexec): pipe execution and the engine behind `uzpack`

The above tools are the products of the [uzpexec](https://github.com/robang74/uzpexec) repo, which completes in full the uChaoSys suite about build and testing TRNG for common hardware or passthrough virtual machines for which the time counting is fine-grained enough to observe CPU/RAM jittering. Which includes almost all of the widespread modern systems.

> [!NOTE]
> 
> However, some peculiar customised systems or very basic or very-old microprocessors do not fit the minimum requirements for fully supporting uChaos stochastics RNG. For those systems, the TRNG gently degrades to work as PRNG continuously seeded by timestamps, or in extreme cases (second-only time granularity or worse) as bare simple PRNG. Hence, to not suppose that passing tests implies that any "*customised*" system can provide entropy.

---

### Quick test

For testing with [unkernel.dev](https://unkernel.dev), copy (`CTRL-C`) and paste (`CTRL-V`) in console:

```text
grep -qw base /etc/profile && \\
nc=--no-check-certificate # base hasn't TLS/SSL support
wget $nc https://raw.githubusercontent.com/robang74/\\
working-in-progress/refs/heads/main/uchaosys.qemu/\\
umkaos-rngtest-wasm.tgz -O-| tar xz && \\
./umkaos 30 | ./rngtest stdin64
```

or

- `wget shorturl.ly/Gr-69 -O-| sh -`

---

### License

- **`(c)`** 2026 – Roberto A. Foglietta &lt;roberto.foglietta@gmail.com&gt;

The overall license for the uChaoSys binaries is dependent on the system components thus the GPLv2 is the reference as the most demanding license among those involved as long as "GPLv2 or later" means GPLv2 as an option.
