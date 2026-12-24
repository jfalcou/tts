<?xml version='1.0' encoding='UTF-8' standalone='yes' ?>
<tagfile doxygen_version="1.16.1" doxygen_gitid="669aeeefca743c148e2d935b3d3c69535c7491e6">
  <compound kind="struct">
    <name>tts::adapter</name>
    <filename>structtts_1_1adapter.html</filename>
    <templarg>typename T</templarg>
  </compound>
  <compound kind="struct">
    <name>tts::as_integer</name>
    <filename>structtts_1_1as__integer.html</filename>
    <templarg>typename G</templarg>
    <member kind="function">
      <type>constexpr</type>
      <name>as_integer</name>
      <anchorfile>structtts_1_1as__integer.html</anchorfile>
      <anchor>a84c3c6a3a19ac601b58199370a500fcc</anchor>
      <arglist>(G g)</arglist>
    </member>
    <member kind="function">
      <type>auto</type>
      <name>operator()</name>
      <anchorfile>structtts_1_1as__integer.html</anchorfile>
      <anchor>a2b5172b350f8c357b7e3ae885871d196</anchor>
      <arglist>(tts::type&lt; D &gt;, auto... args)</arglist>
    </member>
    <member kind="variable">
      <type>G</type>
      <name>generator_</name>
      <anchorfile>structtts_1_1as__integer.html</anchorfile>
      <anchor>ae77f58ed8451ff33a97bf8512dbbbd72</anchor>
      <arglist></arglist>
    </member>
  </compound>
  <compound kind="struct">
    <name>tts::as_signed_integer</name>
    <filename>structtts_1_1as__signed__integer.html</filename>
    <templarg>typename G</templarg>
    <member kind="function">
      <type>constexpr</type>
      <name>as_signed_integer</name>
      <anchorfile>structtts_1_1as__signed__integer.html</anchorfile>
      <anchor>a915a62244ec7669e94a3f2219eff489e</anchor>
      <arglist>(G g)</arglist>
    </member>
    <member kind="function">
      <type>auto</type>
      <name>operator()</name>
      <anchorfile>structtts_1_1as__signed__integer.html</anchorfile>
      <anchor>a2b5172b350f8c357b7e3ae885871d196</anchor>
      <arglist>(tts::type&lt; D &gt;, auto... args)</arglist>
    </member>
    <member kind="variable">
      <type>G</type>
      <name>generator_</name>
      <anchorfile>structtts_1_1as__signed__integer.html</anchorfile>
      <anchor>ae77f58ed8451ff33a97bf8512dbbbd72</anchor>
      <arglist></arglist>
    </member>
  </compound>
  <compound kind="struct">
    <name>tts::base_type</name>
    <filename>structtts_1_1base__type.html</filename>
    <templarg>typename T</templarg>
  </compound>
  <compound kind="class">
    <name>tts::bench::basic_benchmark</name>
    <filename>classtts_1_1bench_1_1basic__benchmark.html</filename>
    <templarg>typename Traits</templarg>
    <member kind="function">
      <type>void</type>
      <name>add</name>
      <anchorfile>classtts_1_1bench_1_1basic__benchmark.html</anchorfile>
      <anchor>acee45204131ac843018b05aa3f4a737b</anchor>
      <arglist>(Name const &amp;row_name, Func func, Values const &amp;... values)</arglist>
    </member>
    <member kind="function">
      <type></type>
      <name>basic_benchmark</name>
      <anchorfile>classtts_1_1bench_1_1basic__benchmark.html</anchorfile>
      <anchor>a14b3b87dc791f952628fb1ba92c9789f</anchor>
      <arglist>(Name const &amp;title, std::size_t epochs=101, std::size_t warmup=100, std::size_t repetitions=5)</arglist>
    </member>
    <member kind="function">
      <type>tts::buffer&lt; measurement &gt;</type>
      <name>run</name>
      <anchorfile>classtts_1_1bench_1_1basic__benchmark.html</anchorfile>
      <anchor>ac4bf75d5eabe031edc06b995df1a9abd</anchor>
      <arglist>()</arglist>
    </member>
    <member kind="function">
      <type></type>
      <name>~basic_benchmark</name>
      <anchorfile>classtts_1_1bench_1_1basic__benchmark.html</anchorfile>
      <anchor>a63b1620e841154fb381443136f781957</anchor>
      <arglist>()</arglist>
    </member>
  </compound>
  <compound kind="struct">
    <name>tts::between</name>
    <filename>structtts_1_1between.html</filename>
    <templarg>typename T</templarg>
    <templarg>typename U</templarg>
    <member kind="function">
      <type>constexpr</type>
      <name>between</name>
      <anchorfile>structtts_1_1between.html</anchorfile>
      <anchor>a856ae9f0c7d426dee33b9f906ca05aa4</anchor>
      <arglist>(T first, U last)</arglist>
    </member>
    <member kind="function">
      <type>D</type>
      <name>operator()</name>
      <anchorfile>structtts_1_1between.html</anchorfile>
      <anchor>a844a4b4b0dcef57c8f97ba2a9f9f4902</anchor>
      <arglist>(tts::type&lt; D &gt;) const</arglist>
    </member>
    <member kind="function">
      <type>D</type>
      <name>operator()</name>
      <anchorfile>structtts_1_1between.html</anchorfile>
      <anchor>aeaad7fb1ee55030411373406d20ae975</anchor>
      <arglist>(tts::type&lt; D &gt;, auto idx, auto sz, auto...) const</arglist>
    </member>
    <member kind="variable">
      <type>T</type>
      <name>first_</name>
      <anchorfile>structtts_1_1between.html</anchorfile>
      <anchor>a64ea600346d2187be9f2968b14304c42</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>U</type>
      <name>last_</name>
      <anchorfile>structtts_1_1between.html</anchorfile>
      <anchor>a93de62bce881fdd0553f860d75648d72</anchor>
      <arglist></arglist>
    </member>
  </compound>
  <compound kind="struct">
    <name>tts::boolean_type</name>
    <filename>structtts_1_1boolean__type.html</filename>
    <templarg>typename T</templarg>
  </compound>
  <compound kind="class">
    <name>tts::buffer</name>
    <filename>classtts_1_1buffer.html</filename>
    <templarg>typename T</templarg>
    <member kind="function">
      <type>decltype(auto)</type>
      <name>begin</name>
      <anchorfile>classtts_1_1buffer.html</anchorfile>
      <anchor>aab3a693e22342fdc5e213b56d8b4500e</anchor>
      <arglist>()</arglist>
    </member>
    <member kind="function">
      <type>decltype(auto)</type>
      <name>begin</name>
      <anchorfile>classtts_1_1buffer.html</anchorfile>
      <anchor>acc1cef73fa54c339898ff5b2877aa3e2</anchor>
      <arglist>() const</arglist>
    </member>
    <member kind="function">
      <type></type>
      <name>buffer</name>
      <anchorfile>classtts_1_1buffer.html</anchorfile>
      <anchor>aa94befad91aff4a6048cfb5219c904dd</anchor>
      <arglist>()</arglist>
    </member>
    <member kind="function">
      <type></type>
      <name>buffer</name>
      <anchorfile>classtts_1_1buffer.html</anchorfile>
      <anchor>adbe583b91dc92a0bbbeeb70fe58a7a99</anchor>
      <arglist>(std::initializer_list&lt; T &gt; init)</arglist>
    </member>
    <member kind="function">
      <type></type>
      <name>buffer</name>
      <anchorfile>classtts_1_1buffer.html</anchorfile>
      <anchor>a6a0aa92f0cadb6a1d6db652b3645c9d8</anchor>
      <arglist>(std::size_t n)</arglist>
    </member>
    <member kind="function">
      <type></type>
      <name>buffer</name>
      <anchorfile>classtts_1_1buffer.html</anchorfile>
      <anchor>a2d610a2a55d6ed1c5f905adb79cc521f</anchor>
      <arglist>(std::size_t n, T val)</arglist>
    </member>
    <member kind="function">
      <type>std::size_t</type>
      <name>capacity</name>
      <anchorfile>classtts_1_1buffer.html</anchorfile>
      <anchor>ab920f7734a1bb13ea973cf45de7a0577</anchor>
      <arglist>() const noexcept</arglist>
    </member>
    <member kind="function">
      <type>T *</type>
      <name>data</name>
      <anchorfile>classtts_1_1buffer.html</anchorfile>
      <anchor>adc1e16b293a89a9ccc9541058b5ca560</anchor>
      <arglist>()</arglist>
    </member>
    <member kind="function">
      <type>T const *</type>
      <name>data</name>
      <anchorfile>classtts_1_1buffer.html</anchorfile>
      <anchor>a302dd31079dd9131c743e7cf25f90953</anchor>
      <arglist>() const</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>emplace_back</name>
      <anchorfile>classtts_1_1buffer.html</anchorfile>
      <anchor>ac294eba73765b9a72a7399d64e8ecd9a</anchor>
      <arglist>(Args &amp;&amp;... args)</arglist>
    </member>
    <member kind="function">
      <type>bool</type>
      <name>empty</name>
      <anchorfile>classtts_1_1buffer.html</anchorfile>
      <anchor>a3f6fc5de06a318920d84f3c3742db07f</anchor>
      <arglist>() const noexcept</arglist>
    </member>
    <member kind="function">
      <type>decltype(auto)</type>
      <name>end</name>
      <anchorfile>classtts_1_1buffer.html</anchorfile>
      <anchor>a8106d6fe502bb8c43b70dae86ac5ec40</anchor>
      <arglist>()</arglist>
    </member>
    <member kind="function">
      <type>decltype(auto)</type>
      <name>end</name>
      <anchorfile>classtts_1_1buffer.html</anchorfile>
      <anchor>af16c9e4e82390621651bed28ac9c73c5</anchor>
      <arglist>() const</arglist>
    </member>
    <member kind="function">
      <type>T &amp;</type>
      <name>operator[]</name>
      <anchorfile>classtts_1_1buffer.html</anchorfile>
      <anchor>a40843144ae0b7f290efb5732db8ff46f</anchor>
      <arglist>(std::size_t i)</arglist>
    </member>
    <member kind="function">
      <type>T const &amp;</type>
      <name>operator[]</name>
      <anchorfile>classtts_1_1buffer.html</anchorfile>
      <anchor>a30bb18a90b130a2dab626e78064cda3e</anchor>
      <arglist>(std::size_t i) const</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>push_back</name>
      <anchorfile>classtts_1_1buffer.html</anchorfile>
      <anchor>aacd6ab493bb7ee51293656dc10ac015a</anchor>
      <arglist>(T &amp;&amp;value)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>push_back</name>
      <anchorfile>classtts_1_1buffer.html</anchorfile>
      <anchor>a1994c3f71226eb920a5eca9e6d5b2e90</anchor>
      <arglist>(T const &amp;value)</arglist>
    </member>
    <member kind="function">
      <type>std::size_t</type>
      <name>size</name>
      <anchorfile>classtts_1_1buffer.html</anchorfile>
      <anchor>a4f7434932a5e343fc55ba86506da43c7</anchor>
      <arglist>() const noexcept</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>swap</name>
      <anchorfile>classtts_1_1buffer.html</anchorfile>
      <anchor>a325b40a2ac962ca93bfca9bc8f17546a</anchor>
      <arglist>(buffer &amp;other) noexcept</arglist>
    </member>
  </compound>
  <compound kind="struct">
    <name>tts::cartesian_product</name>
    <filename>structtts_1_1cartesian__product.html</filename>
    <templarg>typename L1</templarg>
    <templarg>typename L2</templarg>
  </compound>
  <compound kind="struct">
    <name>tts::colorized_sink</name>
    <filename>structtts_1_1colorized__sink.html</filename>
    <base>output_sink</base>
    <member kind="function">
      <type>void</type>
      <name>assertion_failed</name>
      <anchorfile>structtts_1_1colorized__sink.html</anchorfile>
      <anchor>a133c2f3aadd176df4117ae3ecfc1da5d</anchor>
      <arglist>(text const &amp;location, text const &amp;message, bool fatal) override</arglist>
    </member>
    <member kind="function" virtualness="virtual">
      <type>virtual void</type>
      <name>finish</name>
      <anchorfile>structtts_1_1output__sink.html</anchorfile>
      <anchor>add480a9cf3f0b32e06ef6e9b87c36b16</anchor>
      <arglist>()</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>flush</name>
      <anchorfile>structtts_1_1colorized__sink.html</anchorfile>
      <anchor>a04f2540d940cc37b5c2538ed8e5b54be</anchor>
      <arglist>() override</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>suite_aborted</name>
      <anchorfile>structtts_1_1colorized__sink.html</anchorfile>
      <anchor>abecf1abde229ff09baa3c0ca100e5ca3</anchor>
      <arglist>(text const &amp;, counter) override</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>suite_finished</name>
      <anchorfile>structtts_1_1colorized__sink.html</anchorfile>
      <anchor>a543bc99535accbaf2aa2cc3f762a54fc</anchor>
      <arglist>(counter fail_count, counter invalid_count) override</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>suite_metric</name>
      <anchorfile>structtts_1_1colorized__sink.html</anchorfile>
      <anchor>a303f7388096d46c817d566af911eda2c</anchor>
      <arglist>(outcome kind, counter count, counter total) override</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>test_finished</name>
      <anchorfile>structtts_1_1colorized__sink.html</anchorfile>
      <anchor>a81e2abe622172bb2b7863f830d720f53</anchor>
      <arglist>(text const &amp;name, bool passed, bool invalid, nanoseconds duration_ns) override</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>test_started</name>
      <anchorfile>structtts_1_1colorized__sink.html</anchorfile>
      <anchor>a9c515d5a829fda1817aa5b5331ae9fcf</anchor>
      <arglist>(text const &amp;name) override</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>write</name>
      <anchorfile>structtts_1_1colorized__sink.html</anchorfile>
      <anchor>a407fe29fe91e0147d7f28d0de9b0f3de</anchor>
      <arglist>(text const &amp;t) override</arglist>
    </member>
  </compound>
  <compound kind="struct">
    <name>tts::comparison</name>
    <filename>structtts_1_1comparison.html</filename>
    <templarg>typename L</templarg>
    <templarg>typename R</templarg>
  </compound>
  <compound kind="struct">
    <name>tts::conversion</name>
    <filename>structtts_1_1conversion.html</filename>
    <templarg>typename T</templarg>
    <templarg>typename V</templarg>
  </compound>
  <compound kind="struct">
    <name>tts::bench::default_traits</name>
    <filename>structtts_1_1bench_1_1default__traits.html</filename>
    <member kind="function" static="yes">
      <type>static std::size_t</type>
      <name>batch</name>
      <anchorfile>structtts_1_1bench_1_1default__traits.html</anchorfile>
      <anchor>ab086ddac907713571e3f67c26d4795bf</anchor>
      <arglist>(tts::type&lt; Row &gt;)</arglist>
    </member>
    <member kind="function" static="yes">
      <type>static tts::text</type>
      <name>environment</name>
      <anchorfile>structtts_1_1bench_1_1default__traits.html</anchorfile>
      <anchor>ae87fbea40f1adcbbd3fff8f1a906d26e</anchor>
      <arglist>()</arglist>
    </member>
    <member kind="function" static="yes">
      <type>static Buffer const &amp;</type>
      <name>input</name>
      <anchorfile>structtts_1_1bench_1_1default__traits.html</anchorfile>
      <anchor>ae77695cac08e8197c9ed322b0e92d17a</anchor>
      <arglist>(tts::type&lt; Row &gt;, Buffer const &amp;values)</arglist>
    </member>
    <member kind="function" static="yes">
      <type>static tts::text</type>
      <name>unit</name>
      <anchorfile>structtts_1_1bench_1_1default__traits.html</anchorfile>
      <anchor>a08c48fbedfa20e4be4e7a098aa4f9c3c</anchor>
      <arglist>()</arglist>
    </member>
  </compound>
  <compound kind="struct">
    <name>tts::diagnostics_sink</name>
    <filename>structtts_1_1diagnostics__sink.html</filename>
    <base>output_sink</base>
    <member kind="function">
      <type>void</type>
      <name>assertion_failed</name>
      <anchorfile>structtts_1_1diagnostics__sink.html</anchorfile>
      <anchor>a133c2f3aadd176df4117ae3ecfc1da5d</anchor>
      <arglist>(text const &amp;location, text const &amp;message, bool fatal) override</arglist>
    </member>
    <member kind="function" virtualness="virtual">
      <type>virtual void</type>
      <name>finish</name>
      <anchorfile>structtts_1_1output__sink.html</anchorfile>
      <anchor>add480a9cf3f0b32e06ef6e9b87c36b16</anchor>
      <arglist>()</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>flush</name>
      <anchorfile>structtts_1_1diagnostics__sink.html</anchorfile>
      <anchor>a04f2540d940cc37b5c2538ed8e5b54be</anchor>
      <arglist>() override</arglist>
    </member>
    <member kind="function" virtualness="virtual">
      <type>virtual void</type>
      <name>suite_aborted</name>
      <anchorfile>structtts_1_1output__sink.html</anchorfile>
      <anchor>afeebb94c8d91d4e34012d37c4ffc5765</anchor>
      <arglist>(text const &amp;reason, counter not_run)</arglist>
    </member>
    <member kind="function" virtualness="virtual">
      <type>virtual void</type>
      <name>suite_finished</name>
      <anchorfile>structtts_1_1output__sink.html</anchorfile>
      <anchor>ae2f712bc1ee7916ebf1f604d3e1e0937</anchor>
      <arglist>(counter fail_count, counter invalid_count)</arglist>
    </member>
    <member kind="function" virtualness="virtual">
      <type>virtual void</type>
      <name>suite_metric</name>
      <anchorfile>structtts_1_1output__sink.html</anchorfile>
      <anchor>af04fafe73f6df80e5b83106a28b79bc8</anchor>
      <arglist>(outcome kind, counter count, counter total)</arglist>
    </member>
    <member kind="function" virtualness="virtual">
      <type>virtual void</type>
      <name>test_finished</name>
      <anchorfile>structtts_1_1output__sink.html</anchorfile>
      <anchor>aaae89026f8b40fe1076bb8350c3f7c28</anchor>
      <arglist>(text const &amp;title, bool passed, bool invalid, nanoseconds duration_ns)</arglist>
    </member>
    <member kind="function" virtualness="virtual">
      <type>virtual void</type>
      <name>test_started</name>
      <anchorfile>structtts_1_1output__sink.html</anchorfile>
      <anchor>a8c63bf5ed839a5ff0c3ad1a5c2324fb3</anchor>
      <arglist>(text const &amp;title)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>write</name>
      <anchorfile>structtts_1_1diagnostics__sink.html</anchorfile>
      <anchor>a407fe29fe91e0147d7f28d0de9b0f3de</anchor>
      <arglist>(text const &amp;t) override</arglist>
    </member>
  </compound>
  <compound kind="struct">
    <name>tts::display</name>
    <filename>structtts_1_1display.html</filename>
    <templarg>typename T</templarg>
  </compound>
  <compound kind="struct">
    <name>tts::enumeration</name>
    <filename>structtts_1_1enumeration.html</filename>
    <templarg>typename T</templarg>
    <member kind="function" static="yes">
      <type>static constexpr std::uint64_t</type>
      <name>index</name>
      <anchorfile>structtts_1_1enumeration.html</anchorfile>
      <anchor>a1ee324099c0fb5f77d21aab9e8647a7a</anchor>
      <arglist>(T v) noexcept</arglist>
    </member>
    <member kind="function" static="yes">
      <type>static constexpr T</type>
      <name>value</name>
      <anchorfile>structtts_1_1enumeration.html</anchorfile>
      <anchor>ad0a1f7658cc3518ffc19661535b207c2</anchor>
      <arglist>(std::uint64_t i) noexcept</arglist>
    </member>
    <member kind="variable" static="yes">
      <type>static constexpr std::uint64_t</type>
      <name>last</name>
      <anchorfile>structtts_1_1enumeration.html</anchorfile>
      <anchor>af993a092a87ccf106038a5434a0507cb</anchor>
      <arglist></arglist>
    </member>
  </compound>
  <compound kind="struct">
    <name>tts::filter</name>
    <filename>structtts_1_1filter.html</filename>
    <templarg>template&lt; typename &gt; typename Pred</templarg>
    <templarg>typename Type</templarg>
  </compound>
  <compound kind="struct">
    <name>tts::gathering_sink</name>
    <filename>structtts_1_1gathering__sink.html</filename>
    <base>output_sink</base>
    <member kind="function" virtualness="virtual">
      <type>virtual void</type>
      <name>assertion_failed</name>
      <anchorfile>structtts_1_1output__sink.html</anchorfile>
      <anchor>a36146c9eae5ae2bdfc77d11550a0bac1</anchor>
      <arglist>(text const &amp;location, text const &amp;message, bool fatal)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>clear</name>
      <anchorfile>structtts_1_1gathering__sink.html</anchorfile>
      <anchor>ac8bb3912a3ce86b15842e79d0b421204</anchor>
      <arglist>()</arglist>
    </member>
    <member kind="function">
      <type>text const &amp;</type>
      <name>content</name>
      <anchorfile>structtts_1_1gathering__sink.html</anchorfile>
      <anchor>a46ed31fbee9c18146b238e3fd5e71f96</anchor>
      <arglist>() const</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>dump</name>
      <anchorfile>structtts_1_1gathering__sink.html</anchorfile>
      <anchor>accd2600060dbaee3a3b41aed4034c63c</anchor>
      <arglist>()</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>dump</name>
      <anchorfile>structtts_1_1gathering__sink.html</anchorfile>
      <anchor>af6a0c40d7c498cc3c072774bc3407f7f</anchor>
      <arglist>(output_sink &amp;target)</arglist>
    </member>
    <member kind="function" virtualness="virtual">
      <type>virtual void</type>
      <name>finish</name>
      <anchorfile>structtts_1_1output__sink.html</anchorfile>
      <anchor>add480a9cf3f0b32e06ef6e9b87c36b16</anchor>
      <arglist>()</arglist>
    </member>
    <member kind="function" virtualness="virtual">
      <type>virtual void</type>
      <name>flush</name>
      <anchorfile>structtts_1_1output__sink.html</anchorfile>
      <anchor>ad3aed50bc3b4459454ccb8c64f5ced5a</anchor>
      <arglist>()</arglist>
    </member>
    <member kind="function" virtualness="virtual">
      <type>virtual void</type>
      <name>suite_aborted</name>
      <anchorfile>structtts_1_1output__sink.html</anchorfile>
      <anchor>afeebb94c8d91d4e34012d37c4ffc5765</anchor>
      <arglist>(text const &amp;reason, counter not_run)</arglist>
    </member>
    <member kind="function" virtualness="virtual">
      <type>virtual void</type>
      <name>suite_finished</name>
      <anchorfile>structtts_1_1output__sink.html</anchorfile>
      <anchor>ae2f712bc1ee7916ebf1f604d3e1e0937</anchor>
      <arglist>(counter fail_count, counter invalid_count)</arglist>
    </member>
    <member kind="function" virtualness="virtual">
      <type>virtual void</type>
      <name>suite_metric</name>
      <anchorfile>structtts_1_1output__sink.html</anchorfile>
      <anchor>af04fafe73f6df80e5b83106a28b79bc8</anchor>
      <arglist>(outcome kind, counter count, counter total)</arglist>
    </member>
    <member kind="function" virtualness="virtual">
      <type>virtual void</type>
      <name>test_finished</name>
      <anchorfile>structtts_1_1output__sink.html</anchorfile>
      <anchor>aaae89026f8b40fe1076bb8350c3f7c28</anchor>
      <arglist>(text const &amp;title, bool passed, bool invalid, nanoseconds duration_ns)</arglist>
    </member>
    <member kind="function" virtualness="virtual">
      <type>virtual void</type>
      <name>test_started</name>
      <anchorfile>structtts_1_1output__sink.html</anchorfile>
      <anchor>a8c63bf5ed839a5ff0c3ad1a5c2324fb3</anchor>
      <arglist>(text const &amp;title)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>write</name>
      <anchorfile>structtts_1_1gathering__sink.html</anchorfile>
      <anchor>a407fe29fe91e0147d7f28d0de9b0f3de</anchor>
      <arglist>(text const &amp;t) override</arglist>
    </member>
  </compound>
  <compound kind="struct">
    <name>tts::generation</name>
    <filename>structtts_1_1generation.html</filename>
    <templarg>typename T</templarg>
  </compound>
  <compound kind="struct">
    <name>tts::is_randoms</name>
    <filename>structtts_1_1is__randoms.html</filename>
    <templarg>typename G</templarg>
  </compound>
  <compound kind="struct">
    <name>tts::json_sink</name>
    <filename>structtts_1_1json__sink.html</filename>
    <base>output_sink</base>
    <member kind="function">
      <type>void</type>
      <name>assertion_failed</name>
      <anchorfile>structtts_1_1json__sink.html</anchorfile>
      <anchor>a133c2f3aadd176df4117ae3ecfc1da5d</anchor>
      <arglist>(text const &amp;location, text const &amp;message, bool fatal) override</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>clear</name>
      <anchorfile>structtts_1_1json__sink.html</anchorfile>
      <anchor>ac8bb3912a3ce86b15842e79d0b421204</anchor>
      <arglist>()</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>dump</name>
      <anchorfile>structtts_1_1json__sink.html</anchorfile>
      <anchor>accd2600060dbaee3a3b41aed4034c63c</anchor>
      <arglist>()</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>dump</name>
      <anchorfile>structtts_1_1json__sink.html</anchorfile>
      <anchor>af6a0c40d7c498cc3c072774bc3407f7f</anchor>
      <arglist>(output_sink &amp;target)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>finish</name>
      <anchorfile>structtts_1_1json__sink.html</anchorfile>
      <anchor>abae812e22c4958534dc5056bcd36fffc</anchor>
      <arglist>() override</arglist>
    </member>
    <member kind="function" virtualness="virtual">
      <type>virtual void</type>
      <name>flush</name>
      <anchorfile>structtts_1_1output__sink.html</anchorfile>
      <anchor>ad3aed50bc3b4459454ccb8c64f5ced5a</anchor>
      <arglist>()</arglist>
    </member>
    <member kind="function">
      <type>text</type>
      <name>render</name>
      <anchorfile>structtts_1_1json__sink.html</anchorfile>
      <anchor>a3c44daba42c64ed58318647adc693f5f</anchor>
      <arglist>() const</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>suite_aborted</name>
      <anchorfile>structtts_1_1json__sink.html</anchorfile>
      <anchor>af10c6da9a26760abdabe890339df584d</anchor>
      <arglist>(text const &amp;reason, counter not_run) override</arglist>
    </member>
    <member kind="function" virtualness="virtual">
      <type>virtual void</type>
      <name>suite_finished</name>
      <anchorfile>structtts_1_1output__sink.html</anchorfile>
      <anchor>ae2f712bc1ee7916ebf1f604d3e1e0937</anchor>
      <arglist>(counter fail_count, counter invalid_count)</arglist>
    </member>
    <member kind="function" virtualness="virtual">
      <type>virtual void</type>
      <name>suite_metric</name>
      <anchorfile>structtts_1_1output__sink.html</anchorfile>
      <anchor>af04fafe73f6df80e5b83106a28b79bc8</anchor>
      <arglist>(outcome kind, counter count, counter total)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>test_finished</name>
      <anchorfile>structtts_1_1json__sink.html</anchorfile>
      <anchor>a81e2abe622172bb2b7863f830d720f53</anchor>
      <arglist>(text const &amp;name, bool passed, bool invalid, nanoseconds duration_ns) override</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>test_started</name>
      <anchorfile>structtts_1_1json__sink.html</anchorfile>
      <anchor>a9c515d5a829fda1817aa5b5331ae9fcf</anchor>
      <arglist>(text const &amp;name) override</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>write</name>
      <anchorfile>structtts_1_1json__sink.html</anchorfile>
      <anchor>a2836bf239306e0c65e2c45f7bf7d66c9</anchor>
      <arglist>(text const &amp;) override</arglist>
    </member>
  </compound>
  <compound kind="struct">
    <name>tts::junit_sink</name>
    <filename>structtts_1_1junit__sink.html</filename>
    <base>output_sink</base>
    <member kind="function">
      <type>void</type>
      <name>assertion_failed</name>
      <anchorfile>structtts_1_1junit__sink.html</anchorfile>
      <anchor>a133c2f3aadd176df4117ae3ecfc1da5d</anchor>
      <arglist>(text const &amp;location, text const &amp;message, bool fatal) override</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>clear</name>
      <anchorfile>structtts_1_1junit__sink.html</anchorfile>
      <anchor>ac8bb3912a3ce86b15842e79d0b421204</anchor>
      <arglist>()</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>dump</name>
      <anchorfile>structtts_1_1junit__sink.html</anchorfile>
      <anchor>accd2600060dbaee3a3b41aed4034c63c</anchor>
      <arglist>()</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>dump</name>
      <anchorfile>structtts_1_1junit__sink.html</anchorfile>
      <anchor>af6a0c40d7c498cc3c072774bc3407f7f</anchor>
      <arglist>(output_sink &amp;target)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>finish</name>
      <anchorfile>structtts_1_1junit__sink.html</anchorfile>
      <anchor>abae812e22c4958534dc5056bcd36fffc</anchor>
      <arglist>() override</arglist>
    </member>
    <member kind="function" virtualness="virtual">
      <type>virtual void</type>
      <name>flush</name>
      <anchorfile>structtts_1_1output__sink.html</anchorfile>
      <anchor>ad3aed50bc3b4459454ccb8c64f5ced5a</anchor>
      <arglist>()</arglist>
    </member>
    <member kind="function">
      <type>text</type>
      <name>render</name>
      <anchorfile>structtts_1_1junit__sink.html</anchorfile>
      <anchor>a3c44daba42c64ed58318647adc693f5f</anchor>
      <arglist>() const</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>suite_aborted</name>
      <anchorfile>structtts_1_1junit__sink.html</anchorfile>
      <anchor>af10c6da9a26760abdabe890339df584d</anchor>
      <arglist>(text const &amp;reason, counter not_run) override</arglist>
    </member>
    <member kind="function" virtualness="virtual">
      <type>virtual void</type>
      <name>suite_finished</name>
      <anchorfile>structtts_1_1output__sink.html</anchorfile>
      <anchor>ae2f712bc1ee7916ebf1f604d3e1e0937</anchor>
      <arglist>(counter fail_count, counter invalid_count)</arglist>
    </member>
    <member kind="function" virtualness="virtual">
      <type>virtual void</type>
      <name>suite_metric</name>
      <anchorfile>structtts_1_1output__sink.html</anchorfile>
      <anchor>af04fafe73f6df80e5b83106a28b79bc8</anchor>
      <arglist>(outcome kind, counter count, counter total)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>test_finished</name>
      <anchorfile>structtts_1_1junit__sink.html</anchorfile>
      <anchor>a81e2abe622172bb2b7863f830d720f53</anchor>
      <arglist>(text const &amp;name, bool passed, bool invalid, nanoseconds duration_ns) override</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>test_started</name>
      <anchorfile>structtts_1_1junit__sink.html</anchorfile>
      <anchor>a9c515d5a829fda1817aa5b5331ae9fcf</anchor>
      <arglist>(text const &amp;name) override</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>write</name>
      <anchorfile>structtts_1_1junit__sink.html</anchorfile>
      <anchor>a2836bf239306e0c65e2c45f7bf7d66c9</anchor>
      <arglist>(text const &amp;) override</arglist>
    </member>
  </compound>
  <compound kind="struct">
    <name>tts::limits_set</name>
    <filename>structtts_1_1limits__set.html</filename>
    <templarg>typename T</templarg>
    <member kind="typedef">
      <type>T</type>
      <name>type</name>
      <anchorfile>structtts_1_1limits__set.html</anchorfile>
      <anchor>a834c467da58ea1d81821952d3c473b64</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>T</type>
      <name>inf</name>
      <anchorfile>structtts_1_1limits__set.html</anchorfile>
      <anchor>a223ec56c9d67a32f040a85d8909313d3</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>T</type>
      <name>maxflint</name>
      <anchorfile>structtts_1_1limits__set.html</anchorfile>
      <anchor>a655c1409d833487a4a3ceaafa54a776d</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>T</type>
      <name>mindenormal</name>
      <anchorfile>structtts_1_1limits__set.html</anchorfile>
      <anchor>a049aa444b142aa321a6285e95658afc8</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>T</type>
      <name>minf</name>
      <anchorfile>structtts_1_1limits__set.html</anchorfile>
      <anchor>af664afed18056bd93aef7db1d11ea0e4</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>T</type>
      <name>mone</name>
      <anchorfile>structtts_1_1limits__set.html</anchorfile>
      <anchor>a50f15bfc4a696a19aa025c30e60aedf6</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>T</type>
      <name>mzero</name>
      <anchorfile>structtts_1_1limits__set.html</anchorfile>
      <anchor>ae647d917ba1ee876aa9f0e427a77a327</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>T</type>
      <name>nan</name>
      <anchorfile>structtts_1_1limits__set.html</anchorfile>
      <anchor>a17747899ff79db42129cf40f55bb5fe2</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>T</type>
      <name>one</name>
      <anchorfile>structtts_1_1limits__set.html</anchorfile>
      <anchor>a4d21edec525eb08b9d469baa37aa2193</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>T</type>
      <name>smallestposval</name>
      <anchorfile>structtts_1_1limits__set.html</anchorfile>
      <anchor>ae8a48f3d6fa5d68efe8eb3eb2cd709b3</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>T</type>
      <name>valmax</name>
      <anchorfile>structtts_1_1limits__set.html</anchorfile>
      <anchor>ac20e573ddc135b1b58c93edd1d0f3bdc</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>T</type>
      <name>valmin</name>
      <anchorfile>structtts_1_1limits__set.html</anchorfile>
      <anchor>a5640aae386f0325df54b03dc245eecba</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>T</type>
      <name>zero</name>
      <anchorfile>structtts_1_1limits__set.html</anchorfile>
      <anchor>ab4b8627ae663653ab7dc7a2077a732b5</anchor>
      <arglist></arglist>
    </member>
    <member kind="function">
      <type>auto</type>
      <name>limits</name>
      <anchorfile>group__tts__limits.html</anchorfile>
      <anchor>ga5bdd075a33a6dcabef5e5d7e33299727</anchor>
      <arglist>(tts::type&lt; T &gt;)</arglist>
    </member>
  </compound>
  <compound kind="struct">
    <name>tts::logicals</name>
    <filename>structtts_1_1logicals.html</filename>
    <templarg>typename T</templarg>
    <templarg>typename U</templarg>
    <member kind="function">
      <type>constexpr</type>
      <name>logicals</name>
      <anchorfile>structtts_1_1logicals.html</anchorfile>
      <anchor>ac2871a436768c2206bb1500b194a14a9</anchor>
      <arglist>(T v, U k)</arglist>
    </member>
    <member kind="function">
      <type>auto</type>
      <name>operator()</name>
      <anchorfile>structtts_1_1logicals.html</anchorfile>
      <anchor>a37d39cd2bbcdbc9daa116e8acbbd3b03</anchor>
      <arglist>(tts::type&lt; D &gt;) const</arglist>
    </member>
    <member kind="function">
      <type>auto</type>
      <name>operator()</name>
      <anchorfile>structtts_1_1logicals.html</anchorfile>
      <anchor>a01f132a1e185095251fa073dbcb60044</anchor>
      <arglist>(tts::type&lt; D &gt;, auto idx, auto...) const</arglist>
    </member>
    <member kind="variable">
      <type>U</type>
      <name>range</name>
      <anchorfile>structtts_1_1logicals.html</anchorfile>
      <anchor>acaef5fc96590cad92a1e22321a7a6ecf</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>T</type>
      <name>start</name>
      <anchorfile>structtts_1_1logicals.html</anchorfile>
      <anchor>aabdf03baaa15bf0a7d1125fe40349471</anchor>
      <arglist></arglist>
    </member>
  </compound>
  <compound kind="struct">
    <name>tts::bench::measurement</name>
    <filename>structtts_1_1bench_1_1measurement.html</filename>
    <member kind="variable">
      <type>double</type>
      <name>error</name>
      <anchorfile>structtts_1_1bench_1_1measurement.html</anchorfile>
      <anchor>a1ec236df65b93a338aecdf3fa64790f9</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>double</type>
      <name>fastest</name>
      <anchorfile>structtts_1_1bench_1_1measurement.html</anchorfile>
      <anchor>aa561032ddacfb1fa76fc49e6158fd05e</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>double</type>
      <name>slowest</name>
      <anchorfile>structtts_1_1bench_1_1measurement.html</anchorfile>
      <anchor>a1c67ad7003be8b2f4fcda48016c3838b</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>double</type>
      <name>speedup</name>
      <anchorfile>structtts_1_1bench_1_1measurement.html</anchorfile>
      <anchor>a8a8fc6d72fad4faabf6cfbe8901b9e9a</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>double</type>
      <name>speedup_max</name>
      <anchorfile>structtts_1_1bench_1_1measurement.html</anchorfile>
      <anchor>a4eacb807df2a3fda261d138565687c64</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>double</type>
      <name>speedup_min</name>
      <anchorfile>structtts_1_1bench_1_1measurement.html</anchorfile>
      <anchor>a023e365fc6a224a7d0bfde54419d2234</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>double</type>
      <name>time</name>
      <anchorfile>structtts_1_1bench_1_1measurement.html</anchorfile>
      <anchor>ab2d5aa7fce1a14d8bddfb2c333ea9679</anchor>
      <arglist></arglist>
    </member>
  </compound>
  <compound kind="struct">
    <name>tts::options</name>
    <filename>structtts_1_1options.html</filename>
    <member kind="function">
      <type>bool</type>
      <name>is_valid</name>
      <anchorfile>structtts_1_1options.html</anchorfile>
      <anchor>a8ca0e76fa665125f1e50bd1ed8dbd213</anchor>
      <arglist>() const</arglist>
    </member>
    <member kind="function">
      <type>bool</type>
      <name>operator()</name>
      <anchorfile>structtts_1_1options.html</anchorfile>
      <anchor>abb21d3a8d7f3085b8b764a56c709b36f</anchor>
      <arglist>(Flags... fs) const</arglist>
    </member>
    <member kind="function">
      <type>bool</type>
      <name>operator[]</name>
      <anchorfile>structtts_1_1options.html</anchorfile>
      <anchor>a0c5fb2a01cd36ad3a2504764ddec9f69</anchor>
      <arglist>(char const *f) const</arglist>
    </member>
    <member kind="function">
      <type>T</type>
      <name>value</name>
      <anchorfile>structtts_1_1options.html</anchorfile>
      <anchor>ad5b59c89cc3089ebe493201ed669a4d6</anchor>
      <arglist>(Flags... fs) const</arglist>
    </member>
    <member kind="function">
      <type>T</type>
      <name>value</name>
      <anchorfile>structtts_1_1options.html</anchorfile>
      <anchor>a6ed63e1ac0b49930d1b209750b613cef</anchor>
      <arglist>(T that, Flags... fs) const</arglist>
    </member>
  </compound>
  <compound kind="class">
    <name>tts::output_handler</name>
    <filename>classtts_1_1output__handler.html</filename>
    <member kind="function">
      <type>void</type>
      <name>assertion_failed</name>
      <anchorfile>classtts_1_1output__handler.html</anchorfile>
      <anchor>af835492b63559d9cb673f4cbe3f731ba</anchor>
      <arglist>(text const &amp;location, text const &amp;message, bool fatal)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>finish</name>
      <anchorfile>classtts_1_1output__handler.html</anchorfile>
      <anchor>a6dfe1abe0d1eb3ddc1ca081de98b5342</anchor>
      <arglist>()</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>flush</name>
      <anchorfile>classtts_1_1output__handler.html</anchorfile>
      <anchor>adac116554b543b7c4228c018a85882f5</anchor>
      <arglist>()</arglist>
    </member>
    <member kind="function">
      <type></type>
      <name>output_handler</name>
      <anchorfile>classtts_1_1output__handler.html</anchorfile>
      <anchor>a963cf516c4c44834f4468bf27126a27c</anchor>
      <arglist>(output_sink &amp;s=default_sink())</arglist>
    </member>
    <member kind="function">
      <type>output_sink &amp;</type>
      <name>sink</name>
      <anchorfile>classtts_1_1output__handler.html</anchorfile>
      <anchor>af01e8a5740fc5b042c620dfcf9b114c6</anchor>
      <arglist>() const</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>sink</name>
      <anchorfile>classtts_1_1output__handler.html</anchorfile>
      <anchor>aabde43970c4424d9c8fcedc00d184473</anchor>
      <arglist>(output_sink &amp;s)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>suite_aborted</name>
      <anchorfile>classtts_1_1output__handler.html</anchorfile>
      <anchor>aca94817e3c6df74dcb637055c19f988d</anchor>
      <arglist>(text const &amp;reason, counter not_run)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>suite_finished</name>
      <anchorfile>classtts_1_1output__handler.html</anchorfile>
      <anchor>a9aa6fc09ad998b85500a935875ae61bd</anchor>
      <arglist>(counter fail_count, counter invalid_count)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>suite_metric</name>
      <anchorfile>classtts_1_1output__handler.html</anchorfile>
      <anchor>ad97fe2eafced154e3ff8d8f26e4abf96</anchor>
      <arglist>(outcome kind, counter count, counter total)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>test_finished</name>
      <anchorfile>classtts_1_1output__handler.html</anchorfile>
      <anchor>a7fdadf72a3d01f6604f733059e556872</anchor>
      <arglist>(text const &amp;name, bool passed, bool invalid, nanoseconds duration_ns)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>test_started</name>
      <anchorfile>classtts_1_1output__handler.html</anchorfile>
      <anchor>a66009491adfb155a62e23abd2239b9cc</anchor>
      <arglist>(text const &amp;name)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>write</name>
      <anchorfile>classtts_1_1output__handler.html</anchorfile>
      <anchor>a2a274ae0ded7e9df33ef01db7cf62a20</anchor>
      <arglist>(char const *format, Args const &amp;... args)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>write</name>
      <anchorfile>classtts_1_1output__handler.html</anchorfile>
      <anchor>a09f078ebee367368ac8507232273be41</anchor>
      <arglist>(char const *s)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>write</name>
      <anchorfile>classtts_1_1output__handler.html</anchorfile>
      <anchor>a508570d0e8491b925dfd0886c2b27179</anchor>
      <arglist>(text const &amp;t)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>writeln</name>
      <anchorfile>classtts_1_1output__handler.html</anchorfile>
      <anchor>ab17d730dad9cb793c95d9bd3b7002b63</anchor>
      <arglist>(char const *format, Args const &amp;... args)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>writeln</name>
      <anchorfile>classtts_1_1output__handler.html</anchorfile>
      <anchor>a99058b8cd5d80b8ebbcf5160e8afeb6d</anchor>
      <arglist>(char const *s)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>writeln</name>
      <anchorfile>classtts_1_1output__handler.html</anchorfile>
      <anchor>a5847034b69b7194e1e3dfeac022be70a</anchor>
      <arglist>(text const &amp;t=text {})</arglist>
    </member>
    <member kind="function" static="yes">
      <type>static stdout_sink &amp;</type>
      <name>default_sink</name>
      <anchorfile>classtts_1_1output__handler.html</anchorfile>
      <anchor>ad3de9b4b57531489b7f9279f2094ccbe</anchor>
      <arglist>()</arglist>
    </member>
  </compound>
  <compound kind="struct">
    <name>tts::output_sink</name>
    <filename>structtts_1_1output__sink.html</filename>
    <member kind="function" virtualness="virtual">
      <type>virtual void</type>
      <name>assertion_failed</name>
      <anchorfile>structtts_1_1output__sink.html</anchorfile>
      <anchor>a36146c9eae5ae2bdfc77d11550a0bac1</anchor>
      <arglist>(text const &amp;location, text const &amp;message, bool fatal)</arglist>
    </member>
    <member kind="function" virtualness="virtual">
      <type>virtual void</type>
      <name>finish</name>
      <anchorfile>structtts_1_1output__sink.html</anchorfile>
      <anchor>add480a9cf3f0b32e06ef6e9b87c36b16</anchor>
      <arglist>()</arglist>
    </member>
    <member kind="function" virtualness="virtual">
      <type>virtual void</type>
      <name>flush</name>
      <anchorfile>structtts_1_1output__sink.html</anchorfile>
      <anchor>ad3aed50bc3b4459454ccb8c64f5ced5a</anchor>
      <arglist>()</arglist>
    </member>
    <member kind="function" virtualness="virtual">
      <type>virtual void</type>
      <name>suite_aborted</name>
      <anchorfile>structtts_1_1output__sink.html</anchorfile>
      <anchor>afeebb94c8d91d4e34012d37c4ffc5765</anchor>
      <arglist>(text const &amp;reason, counter not_run)</arglist>
    </member>
    <member kind="function" virtualness="virtual">
      <type>virtual void</type>
      <name>suite_finished</name>
      <anchorfile>structtts_1_1output__sink.html</anchorfile>
      <anchor>ae2f712bc1ee7916ebf1f604d3e1e0937</anchor>
      <arglist>(counter fail_count, counter invalid_count)</arglist>
    </member>
    <member kind="function" virtualness="virtual">
      <type>virtual void</type>
      <name>suite_metric</name>
      <anchorfile>structtts_1_1output__sink.html</anchorfile>
      <anchor>af04fafe73f6df80e5b83106a28b79bc8</anchor>
      <arglist>(outcome kind, counter count, counter total)</arglist>
    </member>
    <member kind="function" virtualness="virtual">
      <type>virtual void</type>
      <name>test_finished</name>
      <anchorfile>structtts_1_1output__sink.html</anchorfile>
      <anchor>aaae89026f8b40fe1076bb8350c3f7c28</anchor>
      <arglist>(text const &amp;title, bool passed, bool invalid, nanoseconds duration_ns)</arglist>
    </member>
    <member kind="function" virtualness="virtual">
      <type>virtual void</type>
      <name>test_started</name>
      <anchorfile>structtts_1_1output__sink.html</anchorfile>
      <anchor>a8c63bf5ed839a5ff0c3ad1a5c2324fb3</anchor>
      <arglist>(text const &amp;title)</arglist>
    </member>
    <member kind="function" virtualness="pure">
      <type>virtual void</type>
      <name>write</name>
      <anchorfile>structtts_1_1output__sink.html</anchorfile>
      <anchor>ada8177d04baa0b956f499f2e477c780d</anchor>
      <arglist>(text const &amp;t)=0</arglist>
    </member>
  </compound>
  <compound kind="struct">
    <name>tts::precision</name>
    <filename>structtts_1_1precision.html</filename>
    <templarg>typename T</templarg>
  </compound>
  <compound kind="struct">
    <name>tts::ramp</name>
    <filename>structtts_1_1ramp.html</filename>
    <templarg>typename T</templarg>
    <templarg>typename U</templarg>
    <member kind="function">
      <type>D</type>
      <name>operator()</name>
      <anchorfile>structtts_1_1ramp.html</anchorfile>
      <anchor>a844a4b4b0dcef57c8f97ba2a9f9f4902</anchor>
      <arglist>(tts::type&lt; D &gt;) const</arglist>
    </member>
    <member kind="function">
      <type>D</type>
      <name>operator()</name>
      <anchorfile>structtts_1_1ramp.html</anchorfile>
      <anchor>a90dd5a07eb2043b0908a47e957c51190</anchor>
      <arglist>(tts::type&lt; D &gt;, auto idx, auto...) const</arglist>
    </member>
    <member kind="function">
      <type>constexpr</type>
      <name>ramp</name>
      <anchorfile>structtts_1_1ramp.html</anchorfile>
      <anchor>ab6018c53e91046074a485025cba95f20</anchor>
      <arglist>(T s)</arglist>
    </member>
    <member kind="function">
      <type>constexpr</type>
      <name>ramp</name>
      <anchorfile>structtts_1_1ramp.html</anchorfile>
      <anchor>af0144af35377a2131487df45be4280ae</anchor>
      <arglist>(T s, U st)</arglist>
    </member>
    <member kind="variable">
      <type>T</type>
      <name>start</name>
      <anchorfile>structtts_1_1ramp.html</anchorfile>
      <anchor>aabdf03baaa15bf0a7d1125fe40349471</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>U</type>
      <name>step</name>
      <anchorfile>structtts_1_1ramp.html</anchorfile>
      <anchor>a6142c64971ec918d591f6a95bcf377b8</anchor>
      <arglist></arglist>
    </member>
  </compound>
  <compound kind="struct">
    <name>tts::random_bits</name>
    <filename>structtts_1_1random__bits.html</filename>
    <member kind="function">
      <type>auto</type>
      <name>operator()</name>
      <anchorfile>structtts_1_1random__bits.html</anchorfile>
      <anchor>a8b940702c1911e66e4c0dcd654ddf010</anchor>
      <arglist>(tts::type&lt; D &gt;, auto...)</arglist>
    </member>
  </compound>
  <compound kind="struct">
    <name>tts::random_shift</name>
    <filename>structtts_1_1random__shift.html</filename>
    <member kind="function">
      <type>auto</type>
      <name>operator()</name>
      <anchorfile>structtts_1_1random__shift.html</anchorfile>
      <anchor>a44def45d7e8ac34e0c259fccfdf00c48</anchor>
      <arglist>(tts::type&lt; D &gt;, auto...) const</arglist>
    </member>
  </compound>
  <compound kind="struct">
    <name>tts::randoms</name>
    <filename>structtts_1_1randoms.html</filename>
    <templarg>typename Mn</templarg>
    <templarg>typename Mx</templarg>
    <member kind="typedef">
      <type>void</type>
      <name>random_type</name>
      <anchorfile>structtts_1_1randoms.html</anchorfile>
      <anchor>a1f95798822488c098e67d6b161244a58</anchor>
      <arglist></arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>check</name>
      <anchorfile>structtts_1_1randoms.html</anchorfile>
      <anchor>a35b2bc3482d2c3e8666030830fd9cb63</anchor>
      <arglist>(tts::type&lt; D &gt;) const</arglist>
    </member>
    <member kind="function">
      <type>D</type>
      <name>operator()</name>
      <anchorfile>structtts_1_1randoms.html</anchorfile>
      <anchor>a28e9ba72508be52c9708e3651f0014c9</anchor>
      <arglist>(tts::type&lt; D &gt; t, auto...)</arglist>
    </member>
    <member kind="function">
      <type>constexpr</type>
      <name>randoms</name>
      <anchorfile>structtts_1_1randoms.html</anchorfile>
      <anchor>a3f30899455e7a52a565929276c63929d</anchor>
      <arglist>(Mn mn, Mx mx)</arglist>
    </member>
    <member kind="variable">
      <type>Mx</type>
      <name>maxi</name>
      <anchorfile>structtts_1_1randoms.html</anchorfile>
      <anchor>a2e8880ade2baf30160c0044f7f6b28e1</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>Mn</type>
      <name>mini</name>
      <anchorfile>structtts_1_1randoms.html</anchorfile>
      <anchor>af85757f2745b17d22b3fab234592eaca</anchor>
      <arglist></arglist>
    </member>
  </compound>
  <compound kind="struct">
    <name>tts::rebuild</name>
    <filename>structtts_1_1rebuild.html</filename>
    <templarg>tts_implementation_defined Seq</templarg>
    <templarg>typename U</templarg>
  </compound>
  <compound kind="struct">
    <name>tts::reverse_ramp</name>
    <filename>structtts_1_1reverse__ramp.html</filename>
    <templarg>typename T</templarg>
    <templarg>typename U</templarg>
    <member kind="function">
      <type>D</type>
      <name>operator()</name>
      <anchorfile>structtts_1_1reverse__ramp.html</anchorfile>
      <anchor>a844a4b4b0dcef57c8f97ba2a9f9f4902</anchor>
      <arglist>(tts::type&lt; D &gt;) const</arglist>
    </member>
    <member kind="function">
      <type>D</type>
      <name>operator()</name>
      <anchorfile>structtts_1_1reverse__ramp.html</anchorfile>
      <anchor>ae0adad548909203095776295e950d016</anchor>
      <arglist>(tts::type&lt; D &gt;, I idx, auto sz, auto...) const</arglist>
    </member>
    <member kind="function">
      <type>constexpr</type>
      <name>reverse_ramp</name>
      <anchorfile>structtts_1_1reverse__ramp.html</anchorfile>
      <anchor>ab436bb07137deb3238bb2a44069adf43</anchor>
      <arglist>(T s)</arglist>
    </member>
    <member kind="function">
      <type>constexpr</type>
      <name>reverse_ramp</name>
      <anchorfile>structtts_1_1reverse__ramp.html</anchorfile>
      <anchor>a9dea1eb66556584d047c1f7bc47f8d96</anchor>
      <arglist>(T s, U st)</arglist>
    </member>
    <member kind="variable">
      <type>T</type>
      <name>start</name>
      <anchorfile>structtts_1_1reverse__ramp.html</anchorfile>
      <anchor>aabdf03baaa15bf0a7d1125fe40349471</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>U</type>
      <name>step</name>
      <anchorfile>structtts_1_1reverse__ramp.html</anchorfile>
      <anchor>a6142c64971ec918d591f6a95bcf377b8</anchor>
      <arglist></arglist>
    </member>
  </compound>
  <compound kind="class">
    <name>tts::scoped_sink</name>
    <filename>classtts_1_1scoped__sink.html</filename>
    <member kind="function">
      <type></type>
      <name>scoped_sink</name>
      <anchorfile>classtts_1_1scoped__sink.html</anchorfile>
      <anchor>af0d062d0ab92dc34f08c55b908c77433</anchor>
      <arglist>(output_sink &amp;s)</arglist>
    </member>
  </compound>
  <compound kind="struct">
    <name>tts::stdout_sink</name>
    <filename>structtts_1_1stdout__sink.html</filename>
    <base>output_sink</base>
    <member kind="function" virtualness="virtual">
      <type>virtual void</type>
      <name>assertion_failed</name>
      <anchorfile>structtts_1_1output__sink.html</anchorfile>
      <anchor>a36146c9eae5ae2bdfc77d11550a0bac1</anchor>
      <arglist>(text const &amp;location, text const &amp;message, bool fatal)</arglist>
    </member>
    <member kind="function" virtualness="virtual">
      <type>virtual void</type>
      <name>finish</name>
      <anchorfile>structtts_1_1output__sink.html</anchorfile>
      <anchor>add480a9cf3f0b32e06ef6e9b87c36b16</anchor>
      <arglist>()</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>flush</name>
      <anchorfile>structtts_1_1stdout__sink.html</anchorfile>
      <anchor>a04f2540d940cc37b5c2538ed8e5b54be</anchor>
      <arglist>() override</arglist>
    </member>
    <member kind="function" virtualness="virtual">
      <type>virtual void</type>
      <name>suite_aborted</name>
      <anchorfile>structtts_1_1output__sink.html</anchorfile>
      <anchor>afeebb94c8d91d4e34012d37c4ffc5765</anchor>
      <arglist>(text const &amp;reason, counter not_run)</arglist>
    </member>
    <member kind="function" virtualness="virtual">
      <type>virtual void</type>
      <name>suite_finished</name>
      <anchorfile>structtts_1_1output__sink.html</anchorfile>
      <anchor>ae2f712bc1ee7916ebf1f604d3e1e0937</anchor>
      <arglist>(counter fail_count, counter invalid_count)</arglist>
    </member>
    <member kind="function" virtualness="virtual">
      <type>virtual void</type>
      <name>suite_metric</name>
      <anchorfile>structtts_1_1output__sink.html</anchorfile>
      <anchor>af04fafe73f6df80e5b83106a28b79bc8</anchor>
      <arglist>(outcome kind, counter count, counter total)</arglist>
    </member>
    <member kind="function" virtualness="virtual">
      <type>virtual void</type>
      <name>test_finished</name>
      <anchorfile>structtts_1_1output__sink.html</anchorfile>
      <anchor>aaae89026f8b40fe1076bb8350c3f7c28</anchor>
      <arglist>(text const &amp;title, bool passed, bool invalid, nanoseconds duration_ns)</arglist>
    </member>
    <member kind="function" virtualness="virtual">
      <type>virtual void</type>
      <name>test_started</name>
      <anchorfile>structtts_1_1output__sink.html</anchorfile>
      <anchor>a8c63bf5ed839a5ff0c3ad1a5c2324fb3</anchor>
      <arglist>(text const &amp;title)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>write</name>
      <anchorfile>structtts_1_1stdout__sink.html</anchorfile>
      <anchor>a407fe29fe91e0147d7f28d0de9b0f3de</anchor>
      <arglist>(text const &amp;t) override</arglist>
    </member>
  </compound>
  <compound kind="struct">
    <name>tts::tap_sink</name>
    <filename>structtts_1_1tap__sink.html</filename>
    <base>output_sink</base>
    <member kind="function" virtualness="virtual">
      <type>virtual void</type>
      <name>assertion_failed</name>
      <anchorfile>structtts_1_1output__sink.html</anchorfile>
      <anchor>a36146c9eae5ae2bdfc77d11550a0bac1</anchor>
      <arglist>(text const &amp;location, text const &amp;message, bool fatal)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>clear</name>
      <anchorfile>structtts_1_1tap__sink.html</anchorfile>
      <anchor>ac8bb3912a3ce86b15842e79d0b421204</anchor>
      <arglist>()</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>dump</name>
      <anchorfile>structtts_1_1tap__sink.html</anchorfile>
      <anchor>accd2600060dbaee3a3b41aed4034c63c</anchor>
      <arglist>()</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>dump</name>
      <anchorfile>structtts_1_1tap__sink.html</anchorfile>
      <anchor>af6a0c40d7c498cc3c072774bc3407f7f</anchor>
      <arglist>(output_sink &amp;target)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>finish</name>
      <anchorfile>structtts_1_1tap__sink.html</anchorfile>
      <anchor>abae812e22c4958534dc5056bcd36fffc</anchor>
      <arglist>() override</arglist>
    </member>
    <member kind="function" virtualness="virtual">
      <type>virtual void</type>
      <name>flush</name>
      <anchorfile>structtts_1_1output__sink.html</anchorfile>
      <anchor>ad3aed50bc3b4459454ccb8c64f5ced5a</anchor>
      <arglist>()</arglist>
    </member>
    <member kind="function">
      <type>text</type>
      <name>render</name>
      <anchorfile>structtts_1_1tap__sink.html</anchorfile>
      <anchor>a3c44daba42c64ed58318647adc693f5f</anchor>
      <arglist>() const</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>suite_aborted</name>
      <anchorfile>structtts_1_1tap__sink.html</anchorfile>
      <anchor>af10c6da9a26760abdabe890339df584d</anchor>
      <arglist>(text const &amp;reason, counter not_run) override</arglist>
    </member>
    <member kind="function" virtualness="virtual">
      <type>virtual void</type>
      <name>suite_finished</name>
      <anchorfile>structtts_1_1output__sink.html</anchorfile>
      <anchor>ae2f712bc1ee7916ebf1f604d3e1e0937</anchor>
      <arglist>(counter fail_count, counter invalid_count)</arglist>
    </member>
    <member kind="function" virtualness="virtual">
      <type>virtual void</type>
      <name>suite_metric</name>
      <anchorfile>structtts_1_1output__sink.html</anchorfile>
      <anchor>af04fafe73f6df80e5b83106a28b79bc8</anchor>
      <arglist>(outcome kind, counter count, counter total)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>test_finished</name>
      <anchorfile>structtts_1_1tap__sink.html</anchorfile>
      <anchor>a81e2abe622172bb2b7863f830d720f53</anchor>
      <arglist>(text const &amp;name, bool passed, bool invalid, nanoseconds duration_ns) override</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>test_started</name>
      <anchorfile>structtts_1_1tap__sink.html</anchorfile>
      <anchor>a9c515d5a829fda1817aa5b5331ae9fcf</anchor>
      <arglist>(text const &amp;name) override</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>write</name>
      <anchorfile>structtts_1_1tap__sink.html</anchorfile>
      <anchor>a2836bf239306e0c65e2c45f7bf7d66c9</anchor>
      <arglist>(text const &amp;) override</arglist>
    </member>
  </compound>
  <compound kind="struct">
    <name>tts::text</name>
    <filename>structtts_1_1text.html</filename>
    <member kind="function">
      <type>decltype(auto)</type>
      <name>begin</name>
      <anchorfile>structtts_1_1text.html</anchorfile>
      <anchor>aab3a693e22342fdc5e213b56d8b4500e</anchor>
      <arglist>()</arglist>
    </member>
    <member kind="function">
      <type>decltype(auto)</type>
      <name>begin</name>
      <anchorfile>structtts_1_1text.html</anchorfile>
      <anchor>acc1cef73fa54c339898ff5b2877aa3e2</anchor>
      <arglist>() const</arglist>
    </member>
    <member kind="function">
      <type>char const *</type>
      <name>data</name>
      <anchorfile>structtts_1_1text.html</anchorfile>
      <anchor>a2f12ad9881b95564031ba4c32ed320d8</anchor>
      <arglist>() const</arglist>
    </member>
    <member kind="function">
      <type>decltype(auto)</type>
      <name>end</name>
      <anchorfile>structtts_1_1text.html</anchorfile>
      <anchor>a8106d6fe502bb8c43b70dae86ac5ec40</anchor>
      <arglist>()</arglist>
    </member>
    <member kind="function">
      <type>decltype(auto)</type>
      <name>end</name>
      <anchorfile>structtts_1_1text.html</anchorfile>
      <anchor>af16c9e4e82390621651bed28ac9c73c5</anchor>
      <arglist>() const</arglist>
    </member>
    <member kind="function">
      <type>bool</type>
      <name>is_empty</name>
      <anchorfile>structtts_1_1text.html</anchorfile>
      <anchor>a5a2b7a58dc85678d08752945ff655362</anchor>
      <arglist>() const</arglist>
    </member>
    <member kind="function">
      <type>text</type>
      <name>operator+</name>
      <anchorfile>structtts_1_1text.html</anchorfile>
      <anchor>aabb8a3682a3a18e46e323e7585bfbcee</anchor>
      <arglist>(text const &amp;other) const</arglist>
    </member>
    <member kind="function">
      <type>text &amp;</type>
      <name>operator+=</name>
      <anchorfile>structtts_1_1text.html</anchorfile>
      <anchor>a60b59f0ba722663dce62e2c1ad967a7d</anchor>
      <arglist>(char const *other)</arglist>
    </member>
    <member kind="function">
      <type>text &amp;</type>
      <name>operator+=</name>
      <anchorfile>structtts_1_1text.html</anchorfile>
      <anchor>a4b211c81eb3f28c1c88aac74c2802ae6</anchor>
      <arglist>(text const &amp;other)</arglist>
    </member>
    <member kind="function">
      <type>text &amp;</type>
      <name>operator=</name>
      <anchorfile>structtts_1_1text.html</anchorfile>
      <anchor>a56f1a8303e1ec9187e43c8caece277f7</anchor>
      <arglist>(text &amp;&amp;other) noexcept</arglist>
    </member>
    <member kind="function">
      <type>text &amp;</type>
      <name>operator=</name>
      <anchorfile>structtts_1_1text.html</anchorfile>
      <anchor>aab83bbce890420d8f2efb67dc3ca7321</anchor>
      <arglist>(text const &amp;other)</arglist>
    </member>
    <member kind="function">
      <type>size_t</type>
      <name>size</name>
      <anchorfile>structtts_1_1text.html</anchorfile>
      <anchor>a259cb5a711406a8c3e5d937eb9350cca</anchor>
      <arglist>() const</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>swap</name>
      <anchorfile>structtts_1_1text.html</anchorfile>
      <anchor>a1961d1d35641626bb0d16949cd254d03</anchor>
      <arglist>(text &amp;o) noexcept</arglist>
    </member>
    <member kind="function">
      <type></type>
      <name>text</name>
      <anchorfile>structtts_1_1text.html</anchorfile>
      <anchor>a64a6c7287c565ae61ae2ced068f7bdec</anchor>
      <arglist>()=default</arglist>
    </member>
    <member kind="function">
      <type></type>
      <name>text</name>
      <anchorfile>structtts_1_1text.html</anchorfile>
      <anchor>a2a521415849e806655d8bb3f7bcc3127</anchor>
      <arglist>(char const *format,...)</arglist>
    </member>
    <member kind="function">
      <type></type>
      <name>text</name>
      <anchorfile>structtts_1_1text.html</anchorfile>
      <anchor>aec513bf2faf4d2852fc5ecc40bb4d7bc</anchor>
      <arglist>(char const *ptr)</arglist>
    </member>
    <member kind="function">
      <type></type>
      <name>text</name>
      <anchorfile>structtts_1_1text.html</anchorfile>
      <anchor>a69f0b8e7eef84c0c088c01f3f8dc8e0d</anchor>
      <arglist>(text &amp;&amp;other) noexcept</arglist>
    </member>
    <member kind="function">
      <type></type>
      <name>text</name>
      <anchorfile>structtts_1_1text.html</anchorfile>
      <anchor>a93117d33e8e3b5a26f4caa79baeb064d</anchor>
      <arglist>(text const &amp;other)</arglist>
    </member>
    <member kind="function">
      <type></type>
      <name>~text</name>
      <anchorfile>structtts_1_1text.html</anchorfile>
      <anchor>ae500a113f2a944ea83595bd99307d9a4</anchor>
      <arglist>()</arglist>
    </member>
    <member kind="friend">
      <type>friend OS &amp;</type>
      <name>operator&lt;&lt;</name>
      <anchorfile>structtts_1_1text.html</anchorfile>
      <anchor>a4200922544af112763d493c8021e7d3c</anchor>
      <arglist>(OS &amp;os, text const &amp;t)</arglist>
    </member>
    <member kind="friend">
      <type>friend auto</type>
      <name>operator&lt;=&gt;</name>
      <anchorfile>structtts_1_1text.html</anchorfile>
      <anchor>a899617a31b5a1a6ec53f3f8bb828fdc2</anchor>
      <arglist>(text const &amp;a, char const (&amp;b)[N]) noexcept</arglist>
    </member>
    <member kind="friend">
      <type>friend std::strong_ordering</type>
      <name>operator&lt;=&gt;</name>
      <anchorfile>structtts_1_1text.html</anchorfile>
      <anchor>a5017f7f566c30b51b64afc273cd328ec</anchor>
      <arglist>(text const &amp;a, text const &amp;b) noexcept</arglist>
    </member>
    <member kind="friend">
      <type>friend bool</type>
      <name>operator==</name>
      <anchorfile>structtts_1_1text.html</anchorfile>
      <anchor>a967b4381d08628f186cc61daa1214f00</anchor>
      <arglist>(text const &amp;a, char const *b) noexcept</arglist>
    </member>
    <member kind="friend">
      <type>friend bool</type>
      <name>operator==</name>
      <anchorfile>structtts_1_1text.html</anchorfile>
      <anchor>a80ccce1207f2c1cbee1e0def444710af</anchor>
      <arglist>(text const &amp;a, text const &amp;b) noexcept</arglist>
    </member>
    <member kind="function">
      <type>auto</type>
      <name>operator&quot;&quot;_txt</name>
      <anchorfile>structtts_1_1text.html</anchorfile>
      <anchor>a0e28c364859401832d0b74cbcb76b675</anchor>
      <arglist>(char const *ptr, std::size_t sz)</arglist>
    </member>
    <member kind="function">
      <type>text</type>
      <name>operator+</name>
      <anchorfile>structtts_1_1text.html</anchorfile>
      <anchor>acf4efc24106aeb989f7e13c665d24f17</anchor>
      <arglist>(char const *lhs, text const &amp;rhs)</arglist>
    </member>
    <member kind="function">
      <type>text</type>
      <name>operator+</name>
      <anchorfile>structtts_1_1text.html</anchorfile>
      <anchor>a42497ddde946895eaf82598839ce941d</anchor>
      <arglist>(text const &amp;lhs, char const *rhs)</arglist>
    </member>
  </compound>
  <compound kind="struct">
    <name>tts::type</name>
    <filename>structtts_1_1type.html</filename>
    <templarg>typename T</templarg>
  </compound>
  <compound kind="struct">
    <name>tts::types</name>
    <filename>structtts_1_1types.html</filename>
    <templarg>typename... Ts</templarg>
  </compound>
  <compound kind="struct">
    <name>tts::value</name>
    <filename>structtts_1_1value.html</filename>
    <templarg>typename T</templarg>
    <member kind="function">
      <type>D</type>
      <name>operator()</name>
      <anchorfile>structtts_1_1value.html</anchorfile>
      <anchor>a64f582961f79c765f8b47b4207a247de</anchor>
      <arglist>(tts::type&lt; D &gt;, auto...) const</arglist>
    </member>
    <member kind="function">
      <type>constexpr</type>
      <name>value</name>
      <anchorfile>structtts_1_1value.html</anchorfile>
      <anchor>aec89c2e8195f1db59bbd4f1aa905d104</anchor>
      <arglist>(T v)</arglist>
    </member>
    <member kind="variable">
      <type>T</type>
      <name>seed</name>
      <anchorfile>structtts_1_1value.html</anchorfile>
      <anchor>a451299e21845489d7058f7c2e60afe24</anchor>
      <arglist></arglist>
    </member>
  </compound>
  <compound kind="struct">
    <name>tts::version_type</name>
    <filename>structtts_1_1version__type.html</filename>
    <member kind="variable">
      <type>int</type>
      <name>major</name>
      <anchorfile>structtts_1_1version__type.html</anchorfile>
      <anchor>ac8947941479c38403a09c14a60b03f01</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>int</type>
      <name>minor</name>
      <anchorfile>structtts_1_1version__type.html</anchorfile>
      <anchor>aec7b96885baf2e6f10efbdef9d935a0b</anchor>
      <arglist></arglist>
    </member>
    <member kind="friend">
      <type>friend constexpr auto</type>
      <name>operator&lt;=&gt;</name>
      <anchorfile>structtts_1_1version__type.html</anchorfile>
      <anchor>ae037622c2caf4c770bb285d20d064054</anchor>
      <arglist>(version_type, version_type)=default</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>tools-benchmarks</name>
    <title>Benchmark Utilities</title>
    <filename>group__tools-benchmarks.html</filename>
    <subgroup>tts_register_benchmark</subgroup>
    <subgroup>tts_bench_size</subgroup>
    <subgroup>tts_bench_roll</subgroup>
    <subgroup>tts_bench_random</subgroup>
    <subgroup>tts_bench_convert</subgroup>
    <subgroup>tts_bench_benchmark</subgroup>
    <class kind="class">tts::bench::basic_benchmark</class>
    <class kind="class">tts::buffer</class>
    <class kind="struct">tts::bench::default_traits</class>
    <class kind="struct">tts::bench::measurement</class>
  </compound>
  <compound kind="group">
    <name>tts_register_benchmark</name>
    <title>TTS_REGISTER_BENCHMARK</title>
    <filename>group__tts__register__benchmark.html</filename>
    <member kind="define">
      <type>#define</type>
      <name>TTS_REGISTER_BENCHMARK</name>
      <anchorfile>group__tts__register__benchmark.html</anchorfile>
      <anchor>gac1b56ec25a8c80a16eb03990820cb78a</anchor>
      <arglist>(RUNNER, TYPE, NAME, FUNC,...)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>tts_bench_size</name>
    <title>tts::bench::size</title>
    <filename>group__tts__bench__size.html</filename>
    <member kind="variable">
      <type>constexpr std::size_t</type>
      <name>tts::bench::size</name>
      <anchorfile>group__tts__bench__size.html</anchorfile>
      <anchor>gaa66b7725a5567b78a94e77bd286ca137</anchor>
      <arglist></arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>tts_bench_roll</name>
    <title>tts::bench::roll</title>
    <filename>group__tts__bench__roll.html</filename>
    <member kind="function">
      <type>T</type>
      <name>tts::bench::roll</name>
      <anchorfile>group__tts__bench__roll.html</anchorfile>
      <anchor>gaa1a0be84abface1146d6c50954ecd581</anchor>
      <arglist>(T mini, T maxi)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>tts_bench_random</name>
    <title>tts::bench::random</title>
    <filename>group__tts__bench__random.html</filename>
    <member kind="function">
      <type>tts::buffer&lt; T &gt;</type>
      <name>tts::bench::random</name>
      <anchorfile>group__tts__bench__random.html</anchorfile>
      <anchor>ga58c884980b8b4693376a59cff235dcb7</anchor>
      <arglist>(T mini, T maxi, std::size_t count=size)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>tts_bench_convert</name>
    <title>tts::bench::convert</title>
    <filename>group__tts__bench__convert.html</filename>
    <member kind="function">
      <type>tts::buffer&lt; U &gt;</type>
      <name>tts::bench::convert</name>
      <anchorfile>group__tts__bench__convert.html</anchorfile>
      <anchor>ga7110a503d40ba6bfe977ce39bc5948ac</anchor>
      <arglist>(tts::buffer&lt; T &gt; const &amp;values)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>tts_bench_benchmark</name>
    <title>tts::bench::benchmark</title>
    <filename>group__tts__bench__benchmark.html</filename>
    <member kind="typedef">
      <type>basic_benchmark&lt; default_traits &gt;</type>
      <name>tts::bench::benchmark</name>
      <anchorfile>group__tts__bench__benchmark.html</anchorfile>
      <anchor>ga21bf2f1a8e95254cfeeb713d27fc6058</anchor>
      <arglist></arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>tts_set_abort_handler</name>
    <title>tts::set_abort_handler</title>
    <filename>group__tts__set__abort__handler.html</filename>
    <member kind="function">
      <type>tts_implementation_defined</type>
      <name>tts::set_abort_handler</name>
      <anchorfile>group__tts__set__abort__handler.html</anchorfile>
      <anchor>ga7474cf071bae110a364b110baf3ddd5c</anchor>
      <arglist>(Handler h)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>test-scenario</name>
    <title>Tests definition macros</title>
    <filename>group__test-scenario.html</filename>
    <subgroup>tts_case</subgroup>
    <subgroup>tts_context</subgroup>
    <subgroup>tts_case_in</subgroup>
    <subgroup>tts_case_tpl_in</subgroup>
    <subgroup>tts_constexpr</subgroup>
    <subgroup>tts_consteval</subgroup>
    <subgroup>tts_case_tpl</subgroup>
    <subgroup>tts_case_with</subgroup>
    <subgroup>tts_xfail</subgroup>
    <subgroup>tts_mayfail</subgroup>
    <subgroup>tts_xinvalid</subgroup>
    <subgroup>tts_timeout</subgroup>
    <subgroup>tts_runtime</subgroup>
    <subgroup>tts_constant</subgroup>
    <subgroup>tts_when</subgroup>
    <subgroup>tts_and_then</subgroup>
  </compound>
  <compound kind="group">
    <name>tts_case</name>
    <title>TTS_CASE</title>
    <filename>group__tts__case.html</filename>
    <member kind="define">
      <type>#define</type>
      <name>TTS_CASE</name>
      <anchorfile>group__tts__case.html</anchorfile>
      <anchor>ga8f02c0809d6d7acc4b7eadd9d269cdc5</anchor>
      <arglist>(ID)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>tts_context</name>
    <title>TTS_CONTEXT</title>
    <filename>group__tts__context.html</filename>
    <member kind="define">
      <type>#define</type>
      <name>TTS_CONTEXT</name>
      <anchorfile>group__tts__context.html</anchorfile>
      <anchor>ga17983c7153185ce22470c8bd2b712485</anchor>
      <arglist>(...)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>tts_case_in</name>
    <title>TTS_CASE_IN</title>
    <filename>group__tts__case__in.html</filename>
    <member kind="define">
      <type>#define</type>
      <name>TTS_CASE_IN</name>
      <anchorfile>group__tts__case__in.html</anchorfile>
      <anchor>gafb43727306d05936445bdbfc19271faf</anchor>
      <arglist>(ID,...)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>tts_case_tpl_in</name>
    <title>TTS_CASE_TPL_IN</title>
    <filename>group__tts__case__tpl__in.html</filename>
    <member kind="define">
      <type>#define</type>
      <name>TTS_CASE_TPL_IN</name>
      <anchorfile>group__tts__case__tpl__in.html</anchorfile>
      <anchor>ga0ae70a27320c95cf79dded90b1bfe335</anchor>
      <arglist>(ID, TYPES,...)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>tts_constexpr</name>
    <title>TTS_CONSTEXPR</title>
    <filename>group__tts__constexpr.html</filename>
    <member kind="define">
      <type>#define</type>
      <name>TTS_CONSTEXPR</name>
      <anchorfile>group__tts__constexpr.html</anchorfile>
      <anchor>ga42099927b0ce397c53f0faf21f702a20</anchor>
      <arglist>(ID)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>tts_consteval</name>
    <title>TTS_CONSTEVAL</title>
    <filename>group__tts__consteval.html</filename>
    <member kind="define">
      <type>#define</type>
      <name>TTS_CONSTEVAL</name>
      <anchorfile>group__tts__consteval.html</anchorfile>
      <anchor>ga56836491fb49db2f46b28859756efc7c</anchor>
      <arglist>(ID)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>tts_case_tpl</name>
    <title>TTS_CASE_TPL</title>
    <filename>group__tts__case__tpl.html</filename>
    <member kind="define">
      <type>#define</type>
      <name>TTS_CASE_TPL</name>
      <anchorfile>group__tts__case__tpl.html</anchorfile>
      <anchor>ga00d91e3b8e2f57672cd95ee48992c707</anchor>
      <arglist>(ID,...)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>tts_case_with</name>
    <title>TTS_CASE_WITH</title>
    <filename>group__tts__case__with.html</filename>
    <member kind="define">
      <type>#define</type>
      <name>TTS_CASE_WITH</name>
      <anchorfile>group__tts__case__with.html</anchorfile>
      <anchor>ga0a60c7376c3894c5d3b7c5be8201478f</anchor>
      <arglist>(ID, TYPES,...)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>tts_xfail</name>
    <title>TTS_XFAIL</title>
    <filename>group__tts__xfail.html</filename>
    <member kind="define">
      <type>#define</type>
      <name>TTS_XFAIL</name>
      <anchorfile>group__tts__xfail.html</anchorfile>
      <anchor>gad72988c12f401bb1eb13a4f6788f1d10</anchor>
      <arglist>(ID)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>tts_mayfail</name>
    <title>TTS_MAYFAIL</title>
    <filename>group__tts__mayfail.html</filename>
    <member kind="define">
      <type>#define</type>
      <name>TTS_MAYFAIL</name>
      <anchorfile>group__tts__mayfail.html</anchorfile>
      <anchor>ga4b8a89f672881723dbe70f50e627ebf8</anchor>
      <arglist>(ID)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>tts_xinvalid</name>
    <title>TTS_XINVALID</title>
    <filename>group__tts__xinvalid.html</filename>
    <member kind="define">
      <type>#define</type>
      <name>TTS_XINVALID</name>
      <anchorfile>group__tts__xinvalid.html</anchorfile>
      <anchor>gaf1c68a2be4317b8c67da12e50e997406</anchor>
      <arglist>(ID)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>tts_timeout</name>
    <title>TTS_TIMEOUT</title>
    <filename>group__tts__timeout.html</filename>
    <member kind="define">
      <type>#define</type>
      <name>TTS_TIMEOUT</name>
      <anchorfile>group__tts__timeout.html</anchorfile>
      <anchor>ga761dc95ad62ab8e7781f003c60888386</anchor>
      <arglist>(MS, ID)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>tts_runtime</name>
    <title>tts::runtime</title>
    <filename>group__tts__runtime.html</filename>
    <member kind="variable">
      <type>constexpr tts_implementation_defined</type>
      <name>tts::runtime</name>
      <anchorfile>group__tts__runtime.html</anchorfile>
      <anchor>ga184db034ef23e5d538c2ce427031a5fc</anchor>
      <arglist></arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>tts_constant</name>
    <title>tts::constant</title>
    <filename>group__tts__constant.html</filename>
    <member kind="variable">
      <type>constexpr tts_implementation_defined</type>
      <name>tts::constant</name>
      <anchorfile>group__tts__constant.html</anchorfile>
      <anchor>ga96f3630cb945e079abd73206a03ba4cd</anchor>
      <arglist></arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>tts_report</name>
    <title>tts::report</title>
    <filename>group__tts__report.html</filename>
    <member kind="function">
      <type>int</type>
      <name>tts::report</name>
      <anchorfile>group__tts__report.html</anchorfile>
      <anchor>ga2f15a3e596800b1c2e3488869a28195d</anchor>
      <arglist>(counter fails, counter invalids)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>tts_generators</name>
    <title>Data Generation Utilities</title>
    <filename>group__tts__generators.html</filename>
    <subgroup>tools-generators-custom</subgroup>
    <subgroup>tools-generators-class</subgroup>
  </compound>
  <compound kind="group">
    <name>tools-generators-custom</name>
    <title>Data Generators Customization Points</title>
    <filename>group__tools-generators-custom.html</filename>
    <subgroup>tts_convert_as</subgroup>
    <subgroup>tts_produce</subgroup>
    <class kind="struct">tts::base_type</class>
    <class kind="struct">tts::boolean_type</class>
    <class kind="struct">tts::conversion</class>
    <class kind="struct">tts::enumeration</class>
    <class kind="struct">tts::generation</class>
    <class kind="struct">tts::rebuild</class>
  </compound>
  <compound kind="group">
    <name>tts_convert_as</name>
    <title>tts::convert_as</title>
    <filename>group__tts__convert__as.html</filename>
    <member kind="function">
      <type>auto</type>
      <name>tts::convert_as</name>
      <anchorfile>group__tts__convert__as.html</anchorfile>
      <anchor>ga2c474339f812e0ffb9fb4309df52db92</anchor>
      <arglist>(V const &amp;v, type&lt; T &gt; const &amp;)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>tts_produce</name>
    <title>tts::produce</title>
    <filename>group__tts__produce.html</filename>
    <member kind="function">
      <type>auto</type>
      <name>tts::produce</name>
      <anchorfile>group__tts__produce.html</anchorfile>
      <anchor>gaf8fb3678612618f272e58c7cbebb1783</anchor>
      <arglist>(type&lt; T &gt; const &amp;t, auto g, auto... others)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>tools-generators-class</name>
    <title>Data Generators</title>
    <filename>group__tools-generators-class.html</filename>
    <subgroup>tts_limits</subgroup>
    <subgroup>tts_is_randoms_v</subgroup>
    <subgroup>tts_sweep</subgroup>
    <subgroup>tts_sample</subgroup>
    <class kind="struct">tts::as_integer</class>
    <class kind="struct">tts::as_signed_integer</class>
    <class kind="struct">tts::between</class>
    <class kind="struct">tts::is_randoms</class>
    <class kind="struct">tts::limits_set</class>
    <class kind="struct">tts::logicals</class>
    <class kind="struct">tts::ramp</class>
    <class kind="struct">tts::random_bits</class>
    <class kind="struct">tts::random_shift</class>
    <class kind="struct">tts::randoms</class>
    <class kind="struct">tts::reverse_ramp</class>
    <class kind="struct">tts::value</class>
  </compound>
  <compound kind="group">
    <name>tts_limits</name>
    <title>tts::limits</title>
    <filename>group__tts__limits.html</filename>
    <member kind="function">
      <type>auto</type>
      <name>tts::limits_set::limits</name>
      <anchorfile>group__tts__limits.html</anchorfile>
      <anchor>ga5bdd075a33a6dcabef5e5d7e33299727</anchor>
      <arglist>(tts::type&lt; T &gt;)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>tts_is_randoms_v</name>
    <title>tts::is_randoms_v</title>
    <filename>group__tts__is__randoms__v.html</filename>
    <member kind="variable">
      <type>constexpr bool</type>
      <name>tts::is_randoms_v</name>
      <anchorfile>group__tts__is__randoms__v.html</anchorfile>
      <anchor>gaa64b2eadeb047769d9e1dbc273836545</anchor>
      <arglist></arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>tts_sweep</name>
    <title>tts::sweep</title>
    <filename>group__tts__sweep.html</filename>
    <member kind="variable">
      <type>constexpr tts_implementation_defined</type>
      <name>tts::sweep</name>
      <anchorfile>group__tts__sweep.html</anchorfile>
      <anchor>gae2db7805485f4ebe612a542d1d5f241a</anchor>
      <arglist></arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>tts_sample</name>
    <title>tts::sample</title>
    <filename>group__tts__sample.html</filename>
    <member kind="function">
      <type>constexpr tts_implementation_defined</type>
      <name>tts::sample</name>
      <anchorfile>group__tts__sample.html</anchorfile>
      <anchor>ga059f341609c2df97c25f7a4384dd0941</anchor>
      <arglist>(std::uint64_t n)</arglist>
    </member>
    <member kind="function">
      <type>constexpr tts_implementation_defined</type>
      <name>tts::sample</name>
      <anchorfile>group__tts__sample.html</anchorfile>
      <anchor>ga7e7f659a909ab71a813046f56c2c3461</anchor>
      <arglist>(T lo, T hi, std::uint64_t n)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>tts_pass</name>
    <title>TTS_PASS</title>
    <filename>group__tts__pass.html</filename>
    <member kind="define">
      <type>#define</type>
      <name>TTS_PASS</name>
      <anchorfile>group__tts__pass.html</anchorfile>
      <anchor>ga716bf0e62df7eb57ae864b0a250e445b</anchor>
      <arglist>(...)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>tts_fail</name>
    <title>TTS_FAIL</title>
    <filename>group__tts__fail.html</filename>
    <member kind="define">
      <type>#define</type>
      <name>TTS_FAIL</name>
      <anchorfile>group__tts__fail.html</anchorfile>
      <anchor>gaf153bcc0d0af945474124db046b2d958</anchor>
      <arglist>(...)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>tts_fatal</name>
    <title>TTS_FATAL</title>
    <filename>group__tts__fatal.html</filename>
    <member kind="define">
      <type>#define</type>
      <name>TTS_FATAL</name>
      <anchorfile>group__tts__fatal.html</anchorfile>
      <anchor>gacce7003b6dde780e39e20c3fecdc08bb</anchor>
      <arglist>(...)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>customization-points</name>
    <title>Customization Points</title>
    <filename>group__customization-points.html</filename>
    <subgroup>tts_set_abort_handler</subgroup>
    <subgroup>tts_report</subgroup>
    <subgroup>tts_custom_driver_function</subgroup>
    <subgroup>tts_main</subgroup>
    <subgroup>tts_register_sink</subgroup>
    <subgroup>tts_initialize</subgroup>
  </compound>
  <compound kind="group">
    <name>tts_custom_driver_function</name>
    <title>TTS_CUSTOM_DRIVER_FUNCTION</title>
    <filename>group__tts__custom__driver__function.html</filename>
    <member kind="define">
      <type>#define</type>
      <name>TTS_CUSTOM_DRIVER_FUNCTION</name>
      <anchorfile>group__tts__custom__driver__function.html</anchorfile>
      <anchor>gac451ae42ba6d30988c42480129c8bb59</anchor>
      <arglist></arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>tts_main</name>
    <title>TTS_MAIN</title>
    <filename>group__tts__main.html</filename>
    <member kind="define">
      <type>#define</type>
      <name>TTS_MAIN</name>
      <anchorfile>group__tts__main.html</anchorfile>
      <anchor>ga38edfacbc423bfee9ab6bcbd24c6eef5</anchor>
      <arglist></arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>tts_register_sink</name>
    <title>TTS_REGISTER_SINK</title>
    <filename>group__tts__register__sink.html</filename>
    <member kind="define">
      <type>#define</type>
      <name>TTS_REGISTER_SINK</name>
      <anchorfile>group__tts__register__sink.html</anchorfile>
      <anchor>ga3f9745024163bb654a08ddc99dbce681</anchor>
      <arglist>(NAME, TYPE,...)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>tools-sinks</name>
    <title>Output Sink Classes</title>
    <filename>group__tools-sinks.html</filename>
    <class kind="struct">tts::colorized_sink</class>
    <class kind="struct">tts::diagnostics_sink</class>
    <class kind="struct">tts::json_sink</class>
    <class kind="struct">tts::junit_sink</class>
    <class kind="struct">tts::tap_sink</class>
  </compound>
  <compound kind="group">
    <name>test-basic</name>
    <title>Basic Tests Macros</title>
    <filename>group__test-basic.html</filename>
    <subgroup>tts_pass</subgroup>
    <subgroup>tts_fail</subgroup>
    <subgroup>tts_fatal</subgroup>
    <subgroup>tts_expect</subgroup>
    <subgroup>tts_expect_not</subgroup>
    <subgroup>tts_constexpr_expect</subgroup>
    <subgroup>tts_constexpr_expect_not</subgroup>
  </compound>
  <compound kind="group">
    <name>tts_expect</name>
    <title>TTS_EXPECT</title>
    <filename>group__tts__expect.html</filename>
    <member kind="define">
      <type>#define</type>
      <name>TTS_EXPECT</name>
      <anchorfile>group__tts__expect.html</anchorfile>
      <anchor>gac6b5f64430d5335450f45c6f7b1bbc40</anchor>
      <arglist>(EXPR,...)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>tts_expect_not</name>
    <title>TTS_EXPECT_NOT</title>
    <filename>group__tts__expect__not.html</filename>
    <member kind="define">
      <type>#define</type>
      <name>TTS_EXPECT_NOT</name>
      <anchorfile>group__tts__expect__not.html</anchorfile>
      <anchor>gaaa8c6daa892bf6b6c20d6f049e340567</anchor>
      <arglist>(EXPR,...)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>tts_constexpr_expect</name>
    <title>TTS_CONSTEXPR_EXPECT</title>
    <filename>group__tts__constexpr__expect.html</filename>
    <member kind="define">
      <type>#define</type>
      <name>TTS_CONSTEXPR_EXPECT</name>
      <anchorfile>group__tts__constexpr__expect.html</anchorfile>
      <anchor>ga8f27b3b9b08ab6c181cacb2e79a50591</anchor>
      <arglist>(EXPR,...)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>tts_constexpr_expect_not</name>
    <title>TTS_CONSTEXPR_EXPECT_NOT</title>
    <filename>group__tts__constexpr__expect__not.html</filename>
    <member kind="define">
      <type>#define</type>
      <name>TTS_CONSTEXPR_EXPECT_NOT</name>
      <anchorfile>group__tts__constexpr__expect__not.html</anchorfile>
      <anchor>ga09128df27805375d19d923dadc5f2daf</anchor>
      <arglist>(EXPR,...)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>test-exceptions</name>
    <title>Exception Tests Macros</title>
    <filename>group__test-exceptions.html</filename>
    <subgroup>tts_throw</subgroup>
    <subgroup>tts_no_throw</subgroup>
  </compound>
  <compound kind="group">
    <name>tts_throw</name>
    <title>TTS_THROW</title>
    <filename>group__tts__throw.html</filename>
    <member kind="define">
      <type>#define</type>
      <name>TTS_THROW</name>
      <anchorfile>group__tts__throw.html</anchorfile>
      <anchor>ga55820a3f048b29e7e4f33d0730d072c8</anchor>
      <arglist>(EXPR, EXCEPTION,...)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>tts_no_throw</name>
    <title>TTS_NO_THROW</title>
    <filename>group__tts__no__throw.html</filename>
    <member kind="define">
      <type>#define</type>
      <name>TTS_NO_THROW</name>
      <anchorfile>group__tts__no__throw.html</anchorfile>
      <anchor>ga73a53c85dca47c0b593e451e30d62bec</anchor>
      <arglist>(EXPR,...)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>test-precision</name>
    <title>Precision Tests Macros</title>
    <filename>group__test-precision.html</filename>
    <subgroup>tts_absolute_equal</subgroup>
    <subgroup>tts_relative_equal</subgroup>
    <subgroup>tts_ulp_equal</subgroup>
    <subgroup>tts_ieee_equal</subgroup>
    <subgroup>tts_ulp_range_check</subgroup>
  </compound>
  <compound kind="group">
    <name>tts_absolute_equal</name>
    <title>TTS_ABSOLUTE_EQUAL</title>
    <filename>group__tts__absolute__equal.html</filename>
    <member kind="define">
      <type>#define</type>
      <name>TTS_ABSOLUTE_EQUAL</name>
      <anchorfile>group__tts__absolute__equal.html</anchorfile>
      <anchor>gaf540e2316ab84407390f0b62febfffd1</anchor>
      <arglist>(L, R, N,...)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>tts_relative_equal</name>
    <title>TTS_RELATIVE_EQUAL</title>
    <filename>group__tts__relative__equal.html</filename>
    <member kind="define">
      <type>#define</type>
      <name>TTS_RELATIVE_EQUAL</name>
      <anchorfile>group__tts__relative__equal.html</anchorfile>
      <anchor>ga66fac5cd0984cf9238901308cc60df3e</anchor>
      <arglist>(L, R, N,...)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>tts_ulp_equal</name>
    <title>TTS_ULP_EQUAL</title>
    <filename>group__tts__ulp__equal.html</filename>
    <member kind="define">
      <type>#define</type>
      <name>TTS_ULP_EQUAL</name>
      <anchorfile>group__tts__ulp__equal.html</anchorfile>
      <anchor>ga5813c6197c7af5b0ed77d88ce63592a1</anchor>
      <arglist>(L, R, N,...)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>tts_ieee_equal</name>
    <title>TTS_IEEE_EQUAL</title>
    <filename>group__tts__ieee__equal.html</filename>
    <member kind="define">
      <type>#define</type>
      <name>TTS_IEEE_EQUAL</name>
      <anchorfile>group__tts__ieee__equal.html</anchorfile>
      <anchor>gaab7ac6c9754243b3103e85283cbd2952</anchor>
      <arglist>(L, R,...)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>tts_ulp_range_check</name>
    <title>TTS_ULP_RANGE_CHECK</title>
    <filename>group__tts__ulp__range__check.html</filename>
    <member kind="define">
      <type>#define</type>
      <name>TTS_ULP_RANGE_CHECK</name>
      <anchorfile>group__tts__ulp__range__check.html</anchorfile>
      <anchor>gaa839a99324a6f4a03c536a433d30d2b9</anchor>
      <arglist>(Producer, RefType, NewType, RefFunc, NewFunc,...)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>test-relation</name>
    <title>Relation Tests Macros</title>
    <filename>group__test-relation.html</filename>
    <subgroup>tts_bit_equal</subgroup>
    <subgroup>tts_bit_not_equal</subgroup>
    <subgroup>tts_equal</subgroup>
    <subgroup>tts_not_equal</subgroup>
    <subgroup>tts_less</subgroup>
    <subgroup>tts_greater</subgroup>
    <subgroup>tts_less_equal</subgroup>
    <subgroup>tts_greater_equal</subgroup>
    <subgroup>tts_typed_equal</subgroup>
    <subgroup>tts_typed_not_equal</subgroup>
    <subgroup>tts_typed_less</subgroup>
    <subgroup>tts_typed_greater</subgroup>
    <subgroup>tts_typed_less_equal</subgroup>
    <subgroup>tts_typed_greater_equal</subgroup>
    <subgroup>tts_constexpr_equal</subgroup>
    <subgroup>tts_constexpr_not_equal</subgroup>
    <subgroup>tts_constexpr_less</subgroup>
    <subgroup>tts_constexpr_greater</subgroup>
    <subgroup>tts_constexpr_less_equal</subgroup>
    <subgroup>tts_constexpr_greater_equal</subgroup>
  </compound>
  <compound kind="group">
    <name>tts_bit_equal</name>
    <title>TTS_BIT_EQUAL</title>
    <filename>group__tts__bit__equal.html</filename>
    <member kind="define">
      <type>#define</type>
      <name>TTS_BIT_EQUAL</name>
      <anchorfile>group__tts__bit__equal.html</anchorfile>
      <anchor>ga7e22dd58cf97c15c43af306d4a851717</anchor>
      <arglist>(LHS, RHS,...)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>tts_bit_not_equal</name>
    <title>TTS_BIT_NOT_EQUAL</title>
    <filename>group__tts__bit__not__equal.html</filename>
    <member kind="define">
      <type>#define</type>
      <name>TTS_BIT_NOT_EQUAL</name>
      <anchorfile>group__tts__bit__not__equal.html</anchorfile>
      <anchor>ga077362a50ea4b83fe31f75f6c560cfea</anchor>
      <arglist>(LHS, RHS,...)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>tts_equal</name>
    <title>TTS_EQUAL</title>
    <filename>group__tts__equal.html</filename>
    <member kind="define">
      <type>#define</type>
      <name>TTS_EQUAL</name>
      <anchorfile>group__tts__equal.html</anchorfile>
      <anchor>gafc88cdb469bdc19411c7b0e9f7f33ae1</anchor>
      <arglist>(LHS, RHS,...)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>tts_not_equal</name>
    <title>TTS_NOT_EQUAL</title>
    <filename>group__tts__not__equal.html</filename>
    <member kind="define">
      <type>#define</type>
      <name>TTS_NOT_EQUAL</name>
      <anchorfile>group__tts__not__equal.html</anchorfile>
      <anchor>ga8345709fe68ffaec8be13a17cc001257</anchor>
      <arglist>(LHS, RHS,...)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>tts_less</name>
    <title>TTS_LESS</title>
    <filename>group__tts__less.html</filename>
    <member kind="define">
      <type>#define</type>
      <name>TTS_LESS</name>
      <anchorfile>group__tts__less.html</anchorfile>
      <anchor>ga7682358fd38e60210da710f7d9ba6399</anchor>
      <arglist>(LHS, RHS,...)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>tts_greater</name>
    <title>TTS_GREATER</title>
    <filename>group__tts__greater.html</filename>
    <member kind="define">
      <type>#define</type>
      <name>TTS_GREATER</name>
      <anchorfile>group__tts__greater.html</anchorfile>
      <anchor>gafdc655f9fc11b2894b5be4748b3b4cf2</anchor>
      <arglist>(LHS, RHS,...)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>tts_less_equal</name>
    <title>TTS_LESS_EQUAL</title>
    <filename>group__tts__less__equal.html</filename>
    <member kind="define">
      <type>#define</type>
      <name>TTS_LESS_EQUAL</name>
      <anchorfile>group__tts__less__equal.html</anchorfile>
      <anchor>ga1439009af7ca90350dfe8859bde88926</anchor>
      <arglist>(LHS, RHS,...)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>tts_greater_equal</name>
    <title>TTS_GREATER_EQUAL</title>
    <filename>group__tts__greater__equal.html</filename>
    <member kind="define">
      <type>#define</type>
      <name>TTS_GREATER_EQUAL</name>
      <anchorfile>group__tts__greater__equal.html</anchorfile>
      <anchor>gac4de7d35f38edf73b2a602538100ea23</anchor>
      <arglist>(LHS, RHS,...)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>tts_typed_equal</name>
    <title>TTS_TYPED_EQUAL</title>
    <filename>group__tts__typed__equal.html</filename>
    <member kind="define">
      <type>#define</type>
      <name>TTS_TYPED_EQUAL</name>
      <anchorfile>group__tts__typed__equal.html</anchorfile>
      <anchor>ga2fe1a944ff62f78b3d41014c7da16833</anchor>
      <arglist>(LHS, RHS,...)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>tts_typed_not_equal</name>
    <title>TTS_TYPED_NOT_EQUAL</title>
    <filename>group__tts__typed__not__equal.html</filename>
    <member kind="define">
      <type>#define</type>
      <name>TTS_TYPED_NOT_EQUAL</name>
      <anchorfile>group__tts__typed__not__equal.html</anchorfile>
      <anchor>gab49da0ae0de2c26fc284f41bf04557d4</anchor>
      <arglist>(LHS, RHS,...)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>tts_typed_less</name>
    <title>TTS_TYPED_LESS</title>
    <filename>group__tts__typed__less.html</filename>
    <member kind="define">
      <type>#define</type>
      <name>TTS_TYPED_LESS</name>
      <anchorfile>group__tts__typed__less.html</anchorfile>
      <anchor>ga321b28dabad138008cb5781f6e0f4f85</anchor>
      <arglist>(LHS, RHS,...)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>tts_typed_greater</name>
    <title>TTS_TYPED_GREATER</title>
    <filename>group__tts__typed__greater.html</filename>
    <member kind="define">
      <type>#define</type>
      <name>TTS_TYPED_GREATER</name>
      <anchorfile>group__tts__typed__greater.html</anchorfile>
      <anchor>ga6a90c373a81c24de25c21ab0de876da3</anchor>
      <arglist>(LHS, RHS,...)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>tts_typed_less_equal</name>
    <title>TTS_TYPED_LESS_EQUAL</title>
    <filename>group__tts__typed__less__equal.html</filename>
    <member kind="define">
      <type>#define</type>
      <name>TTS_TYPED_LESS_EQUAL</name>
      <anchorfile>group__tts__typed__less__equal.html</anchorfile>
      <anchor>gaf05aa77455a2ae962c6e00f2086d063d</anchor>
      <arglist>(LHS, RHS,...)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>tts_typed_greater_equal</name>
    <title>TTS_TYPED_GREATER_EQUAL</title>
    <filename>group__tts__typed__greater__equal.html</filename>
    <member kind="define">
      <type>#define</type>
      <name>TTS_TYPED_GREATER_EQUAL</name>
      <anchorfile>group__tts__typed__greater__equal.html</anchorfile>
      <anchor>ga1b3c9829da62a684ca0aebb408e88004</anchor>
      <arglist>(LHS, RHS,...)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>tts_constexpr_equal</name>
    <title>TTS_CONSTEXPR_EQUAL</title>
    <filename>group__tts__constexpr__equal.html</filename>
    <member kind="define">
      <type>#define</type>
      <name>TTS_CONSTEXPR_EQUAL</name>
      <anchorfile>group__tts__constexpr__equal.html</anchorfile>
      <anchor>ga8cef7c5be110750a5fccf13db94a913c</anchor>
      <arglist>(LHS, RHS,...)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>tts_constexpr_not_equal</name>
    <title>TTS_CONSTEXPR_NOT_EQUAL</title>
    <filename>group__tts__constexpr__not__equal.html</filename>
    <member kind="define">
      <type>#define</type>
      <name>TTS_CONSTEXPR_NOT_EQUAL</name>
      <anchorfile>group__tts__constexpr__not__equal.html</anchorfile>
      <anchor>ga1c05dc582ca8e663be1f0b1ce98e1d18</anchor>
      <arglist>(LHS, RHS,...)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>tts_constexpr_less</name>
    <title>TTS_CONSTEXPR_LESS</title>
    <filename>group__tts__constexpr__less.html</filename>
    <member kind="define">
      <type>#define</type>
      <name>TTS_CONSTEXPR_LESS</name>
      <anchorfile>group__tts__constexpr__less.html</anchorfile>
      <anchor>gaf7d95b00a74fb828bbd60b50fb4ee18e</anchor>
      <arglist>(LHS, RHS,...)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>tts_constexpr_greater</name>
    <title>TTS_CONSTEXPR_GREATER</title>
    <filename>group__tts__constexpr__greater.html</filename>
    <member kind="define">
      <type>#define</type>
      <name>TTS_CONSTEXPR_GREATER</name>
      <anchorfile>group__tts__constexpr__greater.html</anchorfile>
      <anchor>gaebbbbfae70585abf5b6be4428b2c5713</anchor>
      <arglist>(LHS, RHS,...)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>tts_constexpr_less_equal</name>
    <title>TTS_CONSTEXPR_LESS_EQUAL</title>
    <filename>group__tts__constexpr__less__equal.html</filename>
    <member kind="define">
      <type>#define</type>
      <name>TTS_CONSTEXPR_LESS_EQUAL</name>
      <anchorfile>group__tts__constexpr__less__equal.html</anchorfile>
      <anchor>ga6650da0ab50af14da5642553aa9f0249</anchor>
      <arglist>(LHS, RHS,...)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>tts_constexpr_greater_equal</name>
    <title>TTS_CONSTEXPR_GREATER_EQUAL</title>
    <filename>group__tts__constexpr__greater__equal.html</filename>
    <member kind="define">
      <type>#define</type>
      <name>TTS_CONSTEXPR_GREATER_EQUAL</name>
      <anchorfile>group__tts__constexpr__greater__equal.html</anchorfile>
      <anchor>ga13898c7492c2bf9ca8b8146cc1510fea</anchor>
      <arglist>(LHS, RHS,...)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>test-sequence</name>
    <title>Sequence Tests Macros</title>
    <filename>group__test-sequence.html</filename>
    <subgroup>tts_all_absolute_equal</subgroup>
    <subgroup>tts_all_relative_equal</subgroup>
    <subgroup>tts_all_ulp_equal</subgroup>
    <subgroup>tts_all_ieee_equal</subgroup>
    <subgroup>tts_all_equal</subgroup>
  </compound>
  <compound kind="group">
    <name>tts_all_absolute_equal</name>
    <title>TTS_ALL_ABSOLUTE_EQUAL</title>
    <filename>group__tts__all__absolute__equal.html</filename>
    <member kind="define">
      <type>#define</type>
      <name>TTS_ALL_ABSOLUTE_EQUAL</name>
      <anchorfile>group__tts__all__absolute__equal.html</anchorfile>
      <anchor>gad825e0df73e1fb1669837cdbd8f4ba40</anchor>
      <arglist>(L, R, N,...)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>tts_all_relative_equal</name>
    <title>TTS_ALL_RELATIVE_EQUAL</title>
    <filename>group__tts__all__relative__equal.html</filename>
    <member kind="define">
      <type>#define</type>
      <name>TTS_ALL_RELATIVE_EQUAL</name>
      <anchorfile>group__tts__all__relative__equal.html</anchorfile>
      <anchor>gaac398cee8b7655a7e49ed6047d7c233b</anchor>
      <arglist>(L, R, N,...)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>tts_all_ulp_equal</name>
    <title>TTS_ALL_ULP_EQUAL</title>
    <filename>group__tts__all__ulp__equal.html</filename>
    <member kind="define">
      <type>#define</type>
      <name>TTS_ALL_ULP_EQUAL</name>
      <anchorfile>group__tts__all__ulp__equal.html</anchorfile>
      <anchor>gab7e461674c9066bbd4c333e50595ab09</anchor>
      <arglist>(L, R, N,...)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>tts_all_ieee_equal</name>
    <title>TTS_ALL_IEEE_EQUAL</title>
    <filename>group__tts__all__ieee__equal.html</filename>
    <member kind="define">
      <type>#define</type>
      <name>TTS_ALL_IEEE_EQUAL</name>
      <anchorfile>group__tts__all__ieee__equal.html</anchorfile>
      <anchor>gaa8195215a7938bde4219b81dbc772a92</anchor>
      <arglist>(L, R,...)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>tts_all_equal</name>
    <title>TTS_ALL_EQUAL</title>
    <filename>group__tts__all__equal.html</filename>
    <member kind="define">
      <type>#define</type>
      <name>TTS_ALL_EQUAL</name>
      <anchorfile>group__tts__all__equal.html</anchorfile>
      <anchor>ga5a93eb80d6f11fdddb2b00616e8c33b7</anchor>
      <arglist>(L, R,...)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>test-types</name>
    <title>Type Tests Macros</title>
    <filename>group__test-types.html</filename>
    <subgroup>tts_type_is</subgroup>
    <subgroup>tts_expr_is</subgroup>
    <subgroup>tts_expect_compiles</subgroup>
    <subgroup>tts_expect_not_compiles</subgroup>
  </compound>
  <compound kind="group">
    <name>tts_type_is</name>
    <title>TTS_TYPE_IS</title>
    <filename>group__tts__type__is.html</filename>
    <member kind="define">
      <type>#define</type>
      <name>TTS_TYPE_IS</name>
      <anchorfile>group__tts__type__is.html</anchorfile>
      <anchor>gae409fedd6a2e86ff8cc2f9c832dcff3f</anchor>
      <arglist>(TYPE, REF,...)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>tts_expr_is</name>
    <title>TTS_EXPR_IS</title>
    <filename>group__tts__expr__is.html</filename>
    <member kind="define">
      <type>#define</type>
      <name>TTS_EXPR_IS</name>
      <anchorfile>group__tts__expr__is.html</anchorfile>
      <anchor>gaefac9e4f88dbb637d5457b45fdd7de5f</anchor>
      <arglist>(EXPR, TYPE,...)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>tts_expect_compiles</name>
    <title>TTS_EXPECT_COMPILES</title>
    <filename>group__tts__expect__compiles.html</filename>
    <member kind="define">
      <type>#define</type>
      <name>TTS_EXPECT_COMPILES</name>
      <anchorfile>group__tts__expect__compiles.html</anchorfile>
      <anchor>ga9127c128ee9f5b4d6bd3b7e7ce78b027</anchor>
      <arglist>(Symbols, Expression,...)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>tts_expect_not_compiles</name>
    <title>TTS_EXPECT_NOT_COMPILES</title>
    <filename>group__tts__expect__not__compiles.html</filename>
    <member kind="define">
      <type>#define</type>
      <name>TTS_EXPECT_NOT_COMPILES</name>
      <anchorfile>group__tts__expect__not__compiles.html</anchorfile>
      <anchor>ga4047df0595cb9937d9d0406581e66a2f</anchor>
      <arglist>(Symbols..., Expression,...)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>tts_when</name>
    <title>TTS_WHEN</title>
    <filename>group__tts__when.html</filename>
    <member kind="define">
      <type>#define</type>
      <name>TTS_WHEN</name>
      <anchorfile>group__tts__when.html</anchorfile>
      <anchor>ga70b895c13fd5ab455fb7c46226fdc6b3</anchor>
      <arglist>(STORY)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>tts_and_then</name>
    <title>TTS_AND_THEN</title>
    <filename>group__tts__and__then.html</filename>
    <member kind="define">
      <type>#define</type>
      <name>TTS_AND_THEN</name>
      <anchorfile>group__tts__and__then.html</anchorfile>
      <anchor>ga36226295afb27d17e36249a61a3864af</anchor>
      <arglist>(MESSAGE)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>tools-text</name>
    <title>Text Utilities</title>
    <filename>group__tools-text.html</filename>
    <subgroup>tts_as_text</subgroup>
    <class kind="struct">tts::display</class>
    <class kind="struct">tts::text</class>
  </compound>
  <compound kind="group">
    <name>tts_as_text</name>
    <title>tts::as_text</title>
    <filename>group__tts__as__text.html</filename>
    <member kind="function">
      <type>text</type>
      <name>tts::as_text</name>
      <anchorfile>group__tts__as__text.html</anchorfile>
      <anchor>gaebb4f6e673ff56e8daea183fedc21034</anchor>
      <arglist>(T const &amp;e)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>tools-comparison</name>
    <title>Comparison Utilities</title>
    <filename>group__tools-comparison.html</filename>
    <class kind="struct">tts::comparison</class>
  </compound>
  <compound kind="group">
    <name>tools-config</name>
    <title>Configuration Utilities</title>
    <filename>group__tools-config.html</filename>
    <subgroup>tts_arguments</subgroup>
    <subgroup>tts_is_verbose</subgroup>
    <subgroup>tts_is_quiet</subgroup>
    <subgroup>tts_is_detailed</subgroup>
    <subgroup>tts_version</subgroup>
    <subgroup>tts_codename</subgroup>
    <class kind="struct">tts::options</class>
    <class kind="struct">tts::version_type</class>
  </compound>
  <compound kind="group">
    <name>tts_initialize</name>
    <title>tts::initialize</title>
    <filename>group__tts__initialize.html</filename>
    <member kind="function">
      <type>void</type>
      <name>tts::initialize</name>
      <anchorfile>group__tts__initialize.html</anchorfile>
      <anchor>gae62e4424e45141baad313b825219b79c</anchor>
      <arglist>(int argc, char const **argv)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>tts_arguments</name>
    <title>tts::arguments</title>
    <filename>group__tts__arguments.html</filename>
    <member kind="function">
      <type>options const &amp;</type>
      <name>tts::arguments</name>
      <anchorfile>group__tts__arguments.html</anchorfile>
      <anchor>gaab0a13902cb30ed59ff9518ec0d0cbdf</anchor>
      <arglist>()</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>tts_random_seed</name>
    <title>tts::random_seed</title>
    <filename>group__tts__random__seed.html</filename>
    <member kind="function">
      <type>int</type>
      <name>tts::random_seed</name>
      <anchorfile>group__tts__random__seed.html</anchorfile>
      <anchor>gabea7bb2dcff5bd6c88130688b92d29de</anchor>
      <arglist>(int base_seed=-1)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>tts_is_verbose</name>
    <title>tts::is_verbose</title>
    <filename>group__tts__is__verbose.html</filename>
    <member kind="function">
      <type>bool</type>
      <name>tts::is_verbose</name>
      <anchorfile>group__tts__is__verbose.html</anchorfile>
      <anchor>ga323aba01db0eccbb36fce697164fae2e</anchor>
      <arglist>()</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>tts_is_quiet</name>
    <title>tts::is_quiet</title>
    <filename>group__tts__is__quiet.html</filename>
    <member kind="function">
      <type>bool</type>
      <name>tts::is_quiet</name>
      <anchorfile>group__tts__is__quiet.html</anchorfile>
      <anchor>ga38866ec8b48a018ffbe5d586bf16c0ec</anchor>
      <arglist>()</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>tts_is_detailed</name>
    <title>tts::is_detailed</title>
    <filename>group__tts__is__detailed.html</filename>
    <member kind="function">
      <type>bool</type>
      <name>tts::is_detailed</name>
      <anchorfile>group__tts__is__detailed.html</anchorfile>
      <anchor>gae8c97f99bc58338b47d779cff07f1234</anchor>
      <arglist>()</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>tools-output</name>
    <title>Output Utilities</title>
    <filename>group__tools-output.html</filename>
    <subgroup>tools-sinks</subgroup>
    <subgroup>tts_outcome</subgroup>
    <subgroup>tts_output</subgroup>
    <subgroup>tts_nanoseconds</subgroup>
    <subgroup>tts_counter</subgroup>
    <class kind="struct">tts::gathering_sink</class>
    <class kind="class">tts::output_handler</class>
    <class kind="struct">tts::output_sink</class>
    <class kind="class">tts::scoped_sink</class>
    <class kind="struct">tts::stdout_sink</class>
  </compound>
  <compound kind="group">
    <name>tts_outcome</name>
    <title>tts::outcome</title>
    <filename>group__tts__outcome.html</filename>
    <member kind="enumeration">
      <type></type>
      <name>tts::outcome</name>
      <anchorfile>group__tts__outcome.html</anchorfile>
      <anchor>gaf47997198e7e7301a1cd8602c7f02acd</anchor>
      <arglist></arglist>
      <enumvalue file="group__tts__outcome.html" anchor="ggaf47997198e7e7301a1cd8602c7f02acda260ca9dd8a4577fc00b7bd5810298076">success</enumvalue>
      <enumvalue file="group__tts__outcome.html" anchor="ggaf47997198e7e7301a1cd8602c7f02acda3ee28fe1a60c95b89d29317f122c7021">failure</enumvalue>
      <enumvalue file="group__tts__outcome.html" anchor="ggaf47997198e7e7301a1cd8602c7f02acdafedb2d84cafe20862cb4399751a8a7e3">invalid</enumvalue>
    </member>
  </compound>
  <compound kind="group">
    <name>tts_output</name>
    <title>tts::output</title>
    <filename>group__tts__output.html</filename>
    <member kind="function">
      <type>output_handler &amp;</type>
      <name>tts::output</name>
      <anchorfile>group__tts__output.html</anchorfile>
      <anchor>ga2480b9426249b708596420b0effaf92c</anchor>
      <arglist>()</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>tools-precision</name>
    <title>Precision Utilities</title>
    <filename>group__tools-precision.html</filename>
    <subgroup>tts_absolute_check</subgroup>
    <subgroup>tts_relative_check</subgroup>
    <subgroup>tts_ulp_check</subgroup>
    <subgroup>tts_ieee_check</subgroup>
    <class kind="struct">tts::adapter</class>
    <class kind="struct">tts::precision</class>
  </compound>
  <compound kind="group">
    <name>tts_absolute_check</name>
    <title>tts::absolute_check</title>
    <filename>group__tts__absolute__check.html</filename>
    <member kind="function">
      <type>double</type>
      <name>tts::absolute_check</name>
      <anchorfile>group__tts__absolute__check.html</anchorfile>
      <anchor>ga27e7d086211138dc300a40160605117b</anchor>
      <arglist>(T const &amp;a, U const &amp;b)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>tts_relative_check</name>
    <title>tts::relative_check</title>
    <filename>group__tts__relative__check.html</filename>
    <member kind="function">
      <type>double</type>
      <name>tts::relative_check</name>
      <anchorfile>group__tts__relative__check.html</anchorfile>
      <anchor>ga548c6cdb6db4481e361e877737a47a0d</anchor>
      <arglist>(T const &amp;a, U const &amp;b)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>tts_ulp_check</name>
    <title>tts::ulp_check</title>
    <filename>group__tts__ulp__check.html</filename>
    <member kind="function">
      <type>double</type>
      <name>tts::ulp_check</name>
      <anchorfile>group__tts__ulp__check.html</anchorfile>
      <anchor>ga2e3036bea5b0e8dc01b9338179a11c75</anchor>
      <arglist>(T const &amp;a, U const &amp;b)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>tts_ieee_check</name>
    <title>tts::ieee_check</title>
    <filename>group__tts__ieee__check.html</filename>
    <member kind="function">
      <type>bool</type>
      <name>tts::ieee_check</name>
      <anchorfile>group__tts__ieee__check.html</anchorfile>
      <anchor>gafa81ce4f2353d56fc6d23174e00fecf3</anchor>
      <arglist>(T const &amp;a, U const &amp;b)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>tools-random</name>
    <title>Utilities</title>
    <filename>group__tools-random.html</filename>
    <subgroup>tts_random_seed</subgroup>
    <subgroup>tts_set_random_seed</subgroup>
    <subgroup>tts_random_value</subgroup>
  </compound>
  <compound kind="group">
    <name>tts_set_random_seed</name>
    <title>tts::set_random_seed</title>
    <filename>group__tts__set__random__seed.html</filename>
    <member kind="function">
      <type>void</type>
      <name>tts::set_random_seed</name>
      <anchorfile>group__tts__set__random__seed.html</anchorfile>
      <anchor>ga4514605c09a3a9bd63916a14d6052ba3</anchor>
      <arglist>(std::uint64_t seed)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>tts_random_value</name>
    <title>tts::random_value</title>
    <filename>group__tts__random__value.html</filename>
    <member kind="function">
      <type>T</type>
      <name>tts::random_value</name>
      <anchorfile>group__tts__random__value.html</anchorfile>
      <anchor>ga773fce1c344afed5049fe80d7fc5736f</anchor>
      <arglist>(T mini, T maxi)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>tools-types</name>
    <title>Type Utilities</title>
    <filename>group__tools-types.html</filename>
    <subgroup>tts_typename_</subgroup>
    <subgroup>tts_name</subgroup>
    <subgroup>tts_real_types</subgroup>
    <subgroup>tts_int_types</subgroup>
    <subgroup>tts_uint_types</subgroup>
    <subgroup>tts_integral_types</subgroup>
    <subgroup>tts_signed_types</subgroup>
    <subgroup>tts_arithmetic_types</subgroup>
    <class kind="struct">tts::cartesian_product</class>
    <class kind="struct">tts::filter</class>
    <class kind="struct">tts::type</class>
    <class kind="struct">tts::types</class>
  </compound>
  <compound kind="group">
    <name>tts_typename_</name>
    <title>tts::typename_</title>
    <filename>group__tts__typename__.html</filename>
    <member kind="variable">
      <type>auto constexpr</type>
      <name>tts::typename_</name>
      <anchorfile>group__tts__typename__.html</anchorfile>
      <anchor>gaf04cf9c36aeac8874357bd743aacc68e</anchor>
      <arglist></arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>tts_name</name>
    <title>tts::name</title>
    <filename>group__tts__name.html</filename>
    <member kind="function">
      <type>constexpr auto</type>
      <name>tts::name</name>
      <anchorfile>group__tts__name.html</anchorfile>
      <anchor>gad46ebde2eedf28cb5f02794e6e3838a2</anchor>
      <arglist>(T const &amp;t)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>tts_real_types</name>
    <title>tts::real_types</title>
    <filename>group__tts__real__types.html</filename>
    <member kind="typedef">
      <type>types&lt; double, float &gt;</type>
      <name>tts::real_types</name>
      <anchorfile>group__tts__real__types.html</anchorfile>
      <anchor>ga3fcad75030b3e6da527792c74cf51403</anchor>
      <arglist></arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>tts_int_types</name>
    <title>tts::int_types</title>
    <filename>group__tts__int__types.html</filename>
    <member kind="typedef">
      <type>types&lt; std::int64_t, std::int32_t, std::int16_t, std::int8_t &gt;</type>
      <name>tts::int_types</name>
      <anchorfile>group__tts__int__types.html</anchorfile>
      <anchor>gadd58e5b81c3bfedb3b72e78ada11e50d</anchor>
      <arglist></arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>tts_uint_types</name>
    <title>tts::uint_types</title>
    <filename>group__tts__uint__types.html</filename>
    <member kind="typedef">
      <type>types&lt; std::uint64_t, std::uint32_t, std::uint16_t, std::uint8_t &gt;</type>
      <name>tts::uint_types</name>
      <anchorfile>group__tts__uint__types.html</anchorfile>
      <anchor>gab012afcb8e992b441cc7209a042e7940</anchor>
      <arglist></arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>tts_integral_types</name>
    <title>tts::integral_types</title>
    <filename>group__tts__integral__types.html</filename>
    <member kind="typedef">
      <type>types&lt; std::int64_t, std::int32_t, std::int16_t, std::int8_t, std::uint64_t, std::uint32_t, std::uint16_t, std::uint8_t &gt;</type>
      <name>tts::integral_types</name>
      <anchorfile>group__tts__integral__types.html</anchorfile>
      <anchor>gabcfae0be33fefecc8a5e5e5e86cd8fbe</anchor>
      <arglist></arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>tts_signed_types</name>
    <title>tts::signed_types</title>
    <filename>group__tts__signed__types.html</filename>
    <member kind="typedef">
      <type>types&lt; double, float, std::int64_t, std::int32_t, std::int16_t, std::int8_t &gt;</type>
      <name>tts::signed_types</name>
      <anchorfile>group__tts__signed__types.html</anchorfile>
      <anchor>ga1522be848c434fb5815e194bd7b04e6a</anchor>
      <arglist></arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>tts_arithmetic_types</name>
    <title>tts::arithmetic_types</title>
    <filename>group__tts__arithmetic__types.html</filename>
    <member kind="typedef">
      <type>types&lt; double, float, std::int64_t, std::int32_t, std::int16_t, std::int8_t, std::uint64_t, std::uint32_t, std::uint16_t, std::uint8_t &gt;</type>
      <name>tts::arithmetic_types</name>
      <anchorfile>group__tts__arithmetic__types.html</anchorfile>
      <anchor>ga768a0e0a0031177a3b1f244be919bd7a</anchor>
      <arglist></arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>tts_nanoseconds</name>
    <title>tts::nanoseconds</title>
    <filename>group__tts__nanoseconds.html</filename>
    <member kind="typedef">
      <type>unsigned long long</type>
      <name>tts::nanoseconds</name>
      <anchorfile>group__tts__nanoseconds.html</anchorfile>
      <anchor>ga87f79fe2342592960a8cbe60e14ca6f2</anchor>
      <arglist></arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>tts_counter</name>
    <title>tts::counter</title>
    <filename>group__tts__counter.html</filename>
    <member kind="typedef">
      <type>unsigned long long</type>
      <name>tts::counter</name>
      <anchorfile>group__tts__counter.html</anchorfile>
      <anchor>gae0a1491c01020ff79bcf118e40b0e5ec</anchor>
      <arglist></arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>tts_version</name>
    <title>version</title>
    <filename>group__tts__version.html</filename>
    <member kind="variable">
      <type>constexpr version_type</type>
      <name>tts::version</name>
      <anchorfile>group__tts__version.html</anchorfile>
      <anchor>ga388fa63f6639fe9a92973535f548a719</anchor>
      <arglist></arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>tts_codename</name>
    <title>codename</title>
    <filename>group__tts__codename.html</filename>
    <member kind="variable">
      <type>constexpr char const  *</type>
      <name>tts::codename</name>
      <anchorfile>group__tts__codename.html</anchorfile>
      <anchor>gaa289ee8afda44499a68bcedc1310cf48</anchor>
      <arglist></arglist>
    </member>
  </compound>
  <compound kind="page">
    <name>benchmarking-design</name>
    <title>Designing a Benchmark</title>
    <filename>benchmarking-design.html</filename>
    <docanchor file="benchmarking-design.html" title="/__w/tts/tts/doc/benchmark_design.md">md__2____w_2tts_2tts_2doc_2benchmark__design</docanchor>
    <docanchor file="benchmarking-design.html" title="Measurement">benchmarking-design-measurement</docanchor>
    <docanchor file="benchmarking-design.html" title="Epoch, warmup, and repetition counts">benchmarking-design-counts</docanchor>
    <docanchor file="benchmarking-design.html" title="Input data">benchmarking-design-inputs</docanchor>
    <docanchor file="benchmarking-design.html" title="Functions">benchmarking-design-functions</docanchor>
    <docanchor file="benchmarking-design.html" title="Baseline">benchmarking-design-baseline</docanchor>
    <docanchor file="benchmarking-design.html" title="Types">benchmarking-design-types</docanchor>
  </compound>
  <compound kind="page">
    <name>benchmarking-results</name>
    <title>Reading the Results</title>
    <filename>benchmarking-results.html</filename>
    <docanchor file="benchmarking-results.html" title="/__w/tts/tts/doc/benchmark_results.md">md__2____w_2tts_2tts_2doc_2benchmark__results</docanchor>
    <docanchor file="benchmarking-results.html" title="Timings">benchmarking-results-timings</docanchor>
    <docanchor file="benchmarking-results.html" title="Time per element">benchmarking-results-time</docanchor>
    <docanchor file="benchmarking-results.html" title="Speedup">benchmarking-results-speedup</docanchor>
    <docanchor file="benchmarking-results.html" title="Efficiency">benchmarking-results-efficiency</docanchor>
    <docanchor file="benchmarking-results.html" title="Stability">benchmarking-results-stability</docanchor>
    <docanchor file="benchmarking-results.html" title="Performance counters">benchmarking-results-counters</docanchor>
    <docanchor file="benchmarking-results.html" title="Information">benchmarking-results-information</docanchor>
    <docanchor file="benchmarking-results.html" title="Checks on measurements">benchmarking-results-measurement</docanchor>
    <docanchor file="benchmarking-results.html" title="CSV file">benchmarking-results-csv</docanchor>
  </compound>
  <compound kind="page">
    <name>benchmarking-traits</name>
    <title>Custom Traits</title>
    <filename>benchmarking-traits.html</filename>
    <docanchor file="benchmarking-traits.html" title="/__w/tts/tts/doc/benchmark_traits.md">md__2____w_2tts_2tts_2doc_2benchmark__traits</docanchor>
    <docanchor file="benchmarking-traits.html" title="Input">benchmarking-traits-input</docanchor>
    <docanchor file="benchmarking-traits.html" title="Environment">benchmarking-traits-environment</docanchor>
    <docanchor file="benchmarking-traits.html" title="Batch">benchmarking-traits-batch</docanchor>
    <docanchor file="benchmarking-traits.html" title="Throughput">benchmarking-traits-throughput</docanchor>
  </compound>
  <compound kind="page">
    <name>benchmarking</name>
    <title>First Benchmark</title>
    <filename>benchmarking.html</filename>
    <docanchor file="benchmarking.html" title="/__w/tts/tts/doc/benchmarking.md">md__2____w_2tts_2tts_2doc_2benchmarking</docanchor>
    <docanchor file="benchmarking.html" title="Input data">benchmarking-inputs</docanchor>
    <docanchor file="benchmarking.html" title="Functions">benchmarking-functions</docanchor>
    <docanchor file="benchmarking.html" title="Benchmark">benchmarking-benchmark</docanchor>
    <docanchor file="benchmarking.html" title="Test case">benchmarking-case</docanchor>
    <docanchor file="benchmarking.html" title="Build">benchmarking-build</docanchor>
    <docanchor file="benchmarking.html" title="Output">benchmarking-output</docanchor>
  </compound>
  <compound kind="page">
    <name>changelog</name>
    <title>Changelog</title>
    <filename>changelog.html</filename>
    <docanchor file="changelog.html" title="/__w/tts/tts/doc/changelog.md">md__2____w_2tts_2tts_2doc_2changelog</docanchor>
  </compound>
  <compound kind="page">
    <name>cli</name>
    <title>Command Line Interface</title>
    <filename>cli.html</filename>
    <docanchor file="cli.html" title="/__w/tts/tts/doc/cli.md">md__2____w_2tts_2tts_2doc_2cli</docanchor>
  </compound>
  <compound kind="page">
    <name>compile-time</name>
    <title>Compile-Time Cost</title>
    <filename>compile-time.html</filename>
    <docanchor file="compile-time.html" title="/__w/tts/tts/doc/compile_time.md">md__2____w_2tts_2tts_2doc_2compile__time</docanchor>
    <docanchor file="compile-time.html" title="Standard headers in TTS">compile-time-headers</docanchor>
    <docanchor file="compile-time.html" title="Objectives">compile-time-why</docanchor>
    <docanchor file="compile-time.html" title="Costly headers">compile-time-cost</docanchor>
    <docanchor file="compile-time.html" title="Acceptable headers">compile-time-fine</docanchor>
    <docanchor file="compile-time.html" title="TTS replacements">compile-time-precedent</docanchor>
    <docanchor file="compile-time.html" title="Other test libraries">compile-time-comparison</docanchor>
    <docanchor file="compile-time.html" title="Protocol">compile-time-comparison-protocol</docanchor>
    <docanchor file="compile-time.html" title="Test code">compile-time-comparison-code</docanchor>
    <docanchor file="compile-time.html" title="Include cost">compile-time-comparison-include</docanchor>
    <docanchor file="compile-time.html" title="Runner libraries">compile-time-comparison-mains</docanchor>
    <docanchor file="compile-time.html" title="Smallest executable">compile-time-comparison-one</docanchor>
    <docanchor file="compile-time.html" title="Single-file executables">compile-time-comparison-cases</docanchor>
    <docanchor file="compile-time.html" title="Marginal cost of a test">compile-time-comparison-tests</docanchor>
    <docanchor file="compile-time.html" title="Multi-file executables">compile-time-comparison-files</docanchor>
  </compound>
  <compound kind="page">
    <name>contributing</name>
    <title>Contributing</title>
    <filename>contributing.html</filename>
    <docanchor file="contributing.html" title="/__w/tts/tts/doc/contributing.md">md__2____w_2tts_2tts_2doc_2contributing</docanchor>
  </compound>
  <compound kind="page">
    <name>customize</name>
    <title>Customizing TTS Behavior</title>
    <filename>customize.html</filename>
    <docanchor file="customize.html" title="/__w/tts/tts/doc/customization.md">md__2____w_2tts_2tts_2doc_2customization</docanchor>
    <docanchor file="customize.html" title="Test driver">customize-driver</docanchor>
    <docanchor file="customize.html" title="Crashed and stuck runs">customize-abort</docanchor>
    <docanchor file="customize.html" title="Display of values">customize-display</docanchor>
    <docanchor file="customize.html" title="Equality and ordering">customize-comparison</docanchor>
    <docanchor file="customize.html" title="Precision measures">customize-precision</docanchor>
    <docanchor file="customize.html" title="Data generators">customize-generator</docanchor>
  </compound>
  <compound kind="page">
    <name>license</name>
    <title>License</title>
    <filename>license.html</filename>
    <docanchor file="license.html" title="/__w/tts/tts/doc/license.md">md__2____w_2tts_2tts_2doc_2license</docanchor>
  </compound>
  <compound kind="page">
    <name>rationale</name>
    <title>Rationale</title>
    <filename>rationale.html</filename>
    <docanchor file="rationale.html" title="/__w/tts/tts/doc/rationale.md">md__2____w_2tts_2tts_2doc_2rationale</docanchor>
    <docanchor file="rationale.html" title="Precision testing">ulp</docanchor>
    <docanchor file="rationale.html" title="Precision metric">ulp-metric</docanchor>
    <docanchor file="rationale.html" title="ULP distance">ulp-computing</docanchor>
    <docanchor file="rationale.html" title="Choice of a precision check">ulp-testing</docanchor>
  </compound>
  <compound kind="page">
    <name>setup</name>
    <title>Installation</title>
    <filename>setup.html</filename>
    <docanchor file="setup.html" title="/__w/tts/tts/doc/setup.md">md__2____w_2tts_2tts_2doc_2setup</docanchor>
    <docanchor file="setup.html" title="Prerequisites">setup-requirements</docanchor>
    <docanchor file="setup.html" title="Installation">setup-install</docanchor>
    <docanchor file="setup.html" title="CPM">setup-cpm</docanchor>
    <docanchor file="setup.html" title="FetchContent">setup-fetchcontent</docanchor>
    <docanchor file="setup.html" title="Git clone">setup-git-clone</docanchor>
    <docanchor file="setup.html" title="Standalone files">setup-standalone</docanchor>
    <docanchor file="setup.html" title="Benchmark utilities">setup-benchmarks</docanchor>
    <docanchor file="setup.html" title="First program">setup-first</docanchor>
  </compound>
  <compound kind="page">
    <name>output-sinks</name>
    <title>Built-in Output Sinks</title>
    <filename>output-sinks.html</filename>
    <docanchor file="output-sinks.html" title="/__w/tts/tts/doc/sinks.md">md__2____w_2tts_2tts_2doc_2sinks</docanchor>
  </compound>
  <compound kind="page">
    <name>testing</name>
    <title>Testing TTS</title>
    <filename>testing.html</filename>
    <docanchor file="testing.html" title="/__w/tts/tts/doc/testing.md">md__2____w_2tts_2tts_2doc_2testing</docanchor>
    <docanchor file="testing.html" title="Running the tests">testing-run</docanchor>
    <docanchor file="testing.html" title="Presets">testing-presets</docanchor>
    <docanchor file="testing.html" title="Memcheck">testing-memcheck</docanchor>
    <docanchor file="testing.html" title="CMake options">testing-options</docanchor>
    <docanchor file="testing.html" title="Test layout">testing-layout</docanchor>
    <docanchor file="testing.html" title="Unit tests">testing-unit</docanchor>
    <docanchor file="testing.html" title="Documentation examples">testing-doc</docanchor>
    <docanchor file="testing.html" title="Failure tests">testing-failure</docanchor>
    <docanchor file="testing.html" title="Integration tests">testing-integration</docanchor>
  </compound>
  <compound kind="page">
    <name>tutorial</name>
    <title>Tutorial</title>
    <filename>tutorial.html</filename>
    <docanchor file="tutorial.html" title="/__w/tts/tts/doc/tutorial.md">md__2____w_2tts_2tts_2doc_2tutorial</docanchor>
    <docanchor file="tutorial.html" title="Test Case">tuto-test-case</docanchor>
    <docanchor file="tutorial.html" title="Build and Run">tuto-run</docanchor>
    <docanchor file="tutorial.html" title="Testing Macros">tuto-macro</docanchor>
  </compound>
  <compound kind="page">
    <name>index</name>
    <title>Introduction</title>
    <filename>index.html</filename>
  </compound>
</tagfile>
